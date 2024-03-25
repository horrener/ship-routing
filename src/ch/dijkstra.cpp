#include "dijkstra.h"

#include "easyloggingpp/easylogging++.h"


namespace ch {


Dijkstra::Dijkstra(IntermediateGraph* g)
        : _g(g)
        , _dist(_g->nodesCount())
        , _visitedNodes(_g->nodesCount())
        , _prevSource(INVALID_NODE)
        , _prevAvoid(INVALID_NODE)
        , _validNodes(_g->nodesCount()) {
    clearPQ(_heap);
    _validNodes.invalidateAll();
}

void Dijkstra::reset(NodeId source) {
    clearPQ(_heap);
    _validNodes.invalidateAll();
    _validNodes.setValid(source);
    _visitedNodes[source] = false;
    _dist[source] = 0;
    _heap.push({0, source, source});
}

Distance Dijkstra::findMinPathDistWithAvoid(NodeId source, NodeId dest, NodeId avoid, Distance potentialShortcutDist) {
    if (source != _prevSource || avoid != _prevAvoid)
        reset(source);

    _prevSource = source;
    _prevAvoid = avoid;

    if (_validNodes.isValid(dest) && (_visitedNodes[dest] || _dist[dest] <= potentialShortcutDist))
        return _dist[dest];

    bool found = false;

    while (!_heap.empty())
    {
        const auto element = _heap.top();
        if (element.distance > potentialShortcutDist)
            break;

        _heap.pop();
        if (_visitedNodes[element.node])
            continue;

        for (const auto& edge: _g->getOutEdges(element.node))
        {
            if (edge.to == avoid)
                continue;

            Distance alt = element.distance + edge.dist;
            if (alt < getDist(edge.to))
            {
                _validNodes.setValid(edge.to);
                _visitedNodes[edge.to] = false;
                _dist[edge.to] = alt;
                _heap.push({alt, edge.to, element.node});
                if (edge.to == dest && alt <= potentialShortcutDist)
                    found = true;
            }
        }

        _visitedNodes[element.node] = true;

        if (element.node == dest || found)
            break;
    }

    return getDist(dest);
}

Distance Dijkstra::getDist(NodeId node) {
    if (_validNodes.isValid(node))
        return _dist[node];
    else
        return INVALID_DIST;
}

    template<class T, class S, class C>
void Dijkstra::clearPQ(std::priority_queue<T, S, C> &q) {
    q = std::priority_queue<T, S, C>();
}

} // ch