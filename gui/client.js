const map = L.map('map').setView([0, 0], 2);
L.tileLayer('https://tile.openstreetmap.org/{z}/{x}/{y}.png', {
    maxZoom: 19,
    attribution: '&copy; <a href="http://www.openstreetmap.org/copyright">OpenStreetMap</a>'
}).addTo(map);

const socket = new WebSocket("ws://localhost:9002");
socket.onopen = function(e) {
    const obj = {};
    obj.request = "graphNodes";
    socket.send(JSON.stringify(obj));
};

const layerGroup = L.layerGroup().addTo(map);
const NodeTypes = {Source: "source", Dest: "dest"};
let currentNodeType = NodeTypes.Source;
let latlngs = [];

let graphNodes = [];
let sourceId = -1;
let destId = -1;
let sourceMarker = null;
let destMarker = null;
const nodesMap = new Map();
let pathPolyline = null;

document.getElementById("sourceBtn").click();

function clear() {
    layerGroup.clearLayers();
}

function addPointToMap(latlng) {
    const bounds = [[latlng[0] - 0.00001, latlng[1] - 0.00001],
                           [latlng[0] + 0.00001, latlng[1] + 0.00001]];
    L.rectangle(bounds, {color: "green", weight: 1, interactive: false,
                         noClip: true, smoothFactor: 1.0, fill: true}).addTo(layerGroup);
}

function processGraphNodes(nodes) {
    graphNodes = [];

    for (let i = 0; i < nodes.length; i++) {
        const nodeId = nodes[i]["id"];
        const latlng = [nodes[i]["lat"], nodes[i]["lon"]];
        graphNodes.push(latlng);
        nodesMap.set(nodeId, latlng);
        //addPointToMap(latlng);
    }
}

function requestPath(e) {
    if (sourceId === -1 || destId === -1)
        return;

    const obj = {};
    obj.request = "path";
    obj.sourceId = sourceId;
    obj.destId = destId;
    obj.method = document.getElementById("method").value;
    socket.send(JSON.stringify(obj));
}

function requestNodes(e) {
    const nodesNum = parseInt(document.getElementById("nodesNum").value);
    if (nodesNum < 0)
        return;

    const obj = {};
    obj.request = "nodes";
    obj.number = nodesNum;
    socket.send(JSON.stringify(obj));
}

function requestGraph(e) {
    const nodesNum = parseInt(document.getElementById("nodesNum").value);
    if (nodesNum < 0)
        return;

    const obj = {};
    obj.request = "graph";
    obj.number = nodesNum;
    socket.send(JSON.stringify(obj));
}

function switchCreatingNodeType(radio) {
    currentNodeType = radio.value;
}

function onMapClick(e) {
    if (graphNodes.length === 0)
        return;

    let r = 6371;
    let minDist = 999999; // km
    let closestNodeId = -1;
    for (let i = 0; i < graphNodes.length; i++) {
        let latitude1 = e.latlng.lat * Math.PI / 180.0;
        let longitude1 = e.latlng.lng * Math.PI / 180.0;
        let latitude2 = graphNodes[i][0] * Math.PI / 180.0;
        let longitude2 = graphNodes[i][1] * Math.PI / 180.0;

        let d = 2 * r * Math.asin(Math.sqrt(
            Math.pow(Math.sin((latitude2 - latitude1) / 2), 2) +
                Math.cos(latitude1) * Math.cos(latitude2) * Math.pow(Math.sin((longitude2 - longitude1) / 2), 2)
        ));

        if (d < minDist) {
            minDist = d;
            closestNodeId = i;
        }
    }

    if (currentNodeType === NodeTypes.Source)
    {
        if (sourceMarker != null)
            map.removeLayer(sourceMarker);
        sourceMarker = new L.marker(graphNodes[closestNodeId]).addTo(map);
        sourceId = closestNodeId;
    }
    else
    {
        if (destMarker != null)
            map.removeLayer(destMarker);
        destMarker = new L.marker(graphNodes[closestNodeId]).addTo(map);
        destId = closestNodeId;
    }
}
map.on('click', onMapClick);

socket.onmessage = function(event) {
    if (typeof event.data === 'string')
    {
        const jsonString = event.data.toString();
        const jsonObj = JSON.parse(jsonString);
        if (!jsonObj.hasOwnProperty("type")) {
            alert("'type' property is missing!");
            return;
        }

        if (jsonObj["type"] === "nodes")
        {
            clear();

            const nodes = jsonObj["nodes"];
            for (let i = 0; i < nodes.length; i++) {
                const latlng = [nodes[i]["lat"], nodes[i]["lon"]];
                addPointToMap(latlng);
            }
        }
        else if (jsonObj["type"] === "graphNodes")
        {
            graphNodes = [];
            const nodes = jsonObj["nodes"];
            for (let i = 0; i < nodes.length; i++) {
                const nodeId = nodes[i]["id"];
                const latlng = [nodes[i]["lat"], nodes[i]["lon"]];
                graphNodes.push(latlng);
                nodesMap.set(nodeId, latlng);
            }
        }
        else if (jsonObj["type"] === "graph")
        {
            clear();

            const nodesMapTmp = new Map();
            const nodes = jsonObj["nodes"];
            for (let i = 0; i < nodes.length; i++) {
                const nodeId = nodes[i]["id"];
                const latlng = [nodes[i]["lat"], nodes[i]["lon"]];
                nodesMapTmp.set(nodeId, latlng);
                addPointToMap(latlng);
            }

            /*const consideredNodesSource = new Map();
            const consideredNodesDest = new Map();*/
            const consideredNodes = new Map();
            const edges = jsonObj["edges"];
            for (let i = 0; i < edges.length; i++) {
                const sourceId = edges[i]["sourceId"];
                const destId = edges[i]["destId"];
                const distance = edges[i]["distance"];

                if (!consideredNodes.has({destId, sourceId})) {
                    L.polyline([nodesMapTmp.get(sourceId), nodesMapTmp.get(destId)], {color: 'red'}).addTo(layerGroup);
                }

                consideredNodes[{sourceId, destId}] = true;
            }
        } else if (jsonObj["type"] === "path") {
            const nodeIds = jsonObj["path"];
            latlngs = new Array(nodeIds.length);

            for (let i = 0; i < nodeIds.length; i++) {
                let id = parseInt(nodeIds[i]);
                latlngs[i] = graphNodes[id];
            }

            if (pathPolyline)
                map.removeLayer(pathPolyline);
            pathPolyline = L.polyline(latlngs, {color: 'red'}).addTo(map);

            document.getElementById("timeLbl").innerHTML = jsonObj["time"];

            if (latlngs.length === 0)
                alert("No path for given START and DEST nodes!");
        } else
            alert("Unknown value of 'type' property!");
    }
};