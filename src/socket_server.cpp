#include "socket_server.h"
#include "preprocessing.h"
#include "node_connector.h"

#include "easyloggingpp/easylogging++.h"

#include "nlohmann/json.hpp"


namespace {
    const int kPortNum = 9002;
}

SocketServer::SocketServer() : _dijkstra(&_g) {
    _server.init_asio();
    _server.clear_access_channels(
            websocketpp::log::alevel::frame_header
            | websocketpp::log::alevel::frame_payload
            | websocketpp::log::alevel::control
            );

#ifndef _WIN32
    _server.set_reuse_addr(true);
#endif

    using websocketpp::lib::placeholders::_1;
    using websocketpp::lib::placeholders::_2;
    using websocketpp::lib::bind;

    _server.set_open_handler(websocketpp::lib::bind(&SocketServer::onOpen, this, websocketpp::lib::placeholders::_1));
    _server.set_message_handler(websocketpp::lib::bind(&SocketServer::onMessage, this, websocketpp::lib::placeholders::_1,
                                     websocketpp::lib::placeholders::_2));
}

SocketServer::~SocketServer() {
    if (_server.is_listening())
        stop();
}

void SocketServer::start(const std::string& graphPath, const std::string& coastlinesPath) {
    LOG(INFO) << "Starting server...";

    _coastlinesPath = coastlinesPath;

    if (_g.nodesCount() == 0)
    {
        std::fstream fstream(graphPath, std::ios_base::in);
        _g.load(fstream);
    }

    if (_server.is_listening())
        return;

    _server.reset();

    _server.listen(kPortNum);
    _server.start_accept();
    try {
        _server.run();
    } catch (websocketpp::exception const &e) {
        LOG(ERROR) << "Couldn't start server: " << e.what();
    } catch (const std::exception &e) {
        LOG(ERROR) << "Couldn't start server: " << e.what();
    } catch (...) {
        LOG(ERROR) << "Couldn't start server: ";
    }
}

void SocketServer::stop() {
    if (!_server.is_listening())
        return;

    _server.stop_listening();

    for (const auto& connection: _connections) {
        websocketpp::lib::error_code errorCode;
        _server.pause_reading(connection, errorCode);
        if (errorCode) {
            continue;
        }

        _server.close(connection, websocketpp::close::status::going_away, "Server stopping.", errorCode);
        if (errorCode) {
            continue;
        }
    }

    LOG(INFO) << "Server is stopped.";
}

void SocketServer::onOpen(websocketpp::connection_hdl hdl) {
    _connections.push_back(hdl);
}

void SocketServer::onMessage(websocketpp::connection_hdl hdl,
                             websocketpp::server<websocketpp::config::asio>::message_ptr msg) {
    using json = nlohmann::ordered_json;
    json messageObj;

    try {
        messageObj = json::parse(msg->get_payload());
        const auto request = messageObj["request"].get<std::string>();

        if (request == "graph")
        {
            int nodesNum = messageObj["number"].get<int>();
            LOG(INFO) << "Received a request to generate graph with " << nodesNum << " nodes.";

            loadCoastlines();

            Graph g;
            _generator.run(nodesNum, &g);

            NodeConnector connector(&g);
            connector.run();

            json responseObj;
            responseObj["type"] = "graph";
            responseObj["nodes"] = nodesToJsonObjs(g.nodes());
            responseObj["edges"] = edgesToJsonObjs(g.nodes());

            _server.send(hdl, responseObj.dump(), msg->get_opcode());
            LOG(INFO) << "Sent generated graph.";
        }
        else if (request == "graphNodes")
        {
            LOG(INFO) << "Received a request to send graph with 4.000.000 nodes.";

            json responseObj;
            responseObj["type"] = "graphNodes";
            responseObj["nodes"] = nodesToJsonObjs(_g.nodes());

            LOG(INFO) << "Sent graph.";
            _server.send(hdl, responseObj.dump(), msg->get_opcode());
        }
        else if (request == "dijkstra")
        {
            int sourceId = messageObj["sourceId"].get<int>();
            int destId = messageObj["destId"].get<int>();
            LOG(INFO) << "Received a request to find path between nodes " << sourceId << " and " << destId;

            long time;
            const auto path = _dijkstra.run(sourceId, destId, time);

            json responseObj;
            responseObj["type"] = "path";
            responseObj["path"] = path;
            responseObj["time"] = time;

            _server.send(hdl, responseObj.dump(), msg->get_opcode());
            LOG(INFO) << "Sent dijkstra run results.";
        }
        else if (request == "nodes")
        {
            int nodesNum = messageObj["number"].get<int>();
            LOG(INFO) << "Received a request to generate " << nodesNum << " nodes.";

            loadCoastlines();

            Graph g;
            _generator.run(nodesNum, &g);

            json responseObj;
            responseObj["type"] = "nodes";
            responseObj["nodes"] = nodesToJsonObjs(g.nodes());

            _server.send(hdl, responseObj.dump(), msg->get_opcode());
            LOG(INFO) << "Sent generated nodes.";
        }
    }
    catch (json::exception& e) {
        LOG(ERROR) << e.what();
    }
}

void SocketServer::loadCoastlines() {
    if (!_isCoastlinesLoaded)
    {
        preprocessing::Coastlines coastlines;
        preprocessing::load_coastlines(coastlines, _coastlinesPath);
        _generator.setCoastlines(coastlines);
        _isCoastlinesLoaded = true;
    }
}

std::vector<nlohmann::ordered_json> SocketServer::nodesToJsonObjs(const std::vector<Node *> &nodes) {
    using json = nlohmann::ordered_json;
    std::vector<json> nodeObjs;
    for (const auto* node: nodes)
    {
        json nodeObj;
        nodeObj["id"] = node->id();
        nodeObj["lat"] = node->lat();
        nodeObj["lon"] = node->lon();
        nodeObjs.push_back(nodeObj);
    }
    return nodeObjs;
}

std::vector<nlohmann::ordered_json> SocketServer::edgesToJsonObjs(const std::vector<Node *> &nodes) {
    using json = nlohmann::ordered_json;
    std::vector<json> edgeObjs;
    for (const auto* node: nodes)
    {
        json edgeObj;
        edgeObj["sourceId"] = node->id();

        std::vector<json> destObjs;
        const auto destinations = node->destinations();
        for (const auto& [dest, distance] : destinations) {
            json destObj;
            destObj["destId"] = dest->id();
            destObj["distance"] = distance;
            destObjs.push_back(destObj);
        }

        edgeObj["destinations"] = destObjs;

        edgeObjs.push_back(edgeObj);
    }
    return edgeObjs;
}
