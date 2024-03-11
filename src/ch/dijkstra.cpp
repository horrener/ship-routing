#include "dijkstra.h"

#include <cmath>
#include <chrono>

#include "easyloggingpp/easylogging++.h"


namespace ch {


Dijkstra::Dijkstra(IntermediateGraph* g)
        : _g(g)
        , _dist(_g->nodesCount())
        , _visitedNodes(_g->nodesCount())
        , _prevRank(-1)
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

unsigned int Dijkstra::findMinPathDistWithAvoid(NodeId source, NodeId dest, NodeId avoid, Rank currentRank, unsigned int potentialShortcutDist) {
    if (currentRank != _prevRank || source != _prevSource || avoid != _prevAvoid)
        reset(source);

    _prevRank = currentRank;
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

            unsigned int alt = element.distance + edge.dist;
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

    /*if (currentRank > 35)
        LOG(INFO) << count << " " << countMin;*/
    /*if (count == 1)
        LOG(INFO) << count << " " << countMin << " " << getDist(dest) << " " << found << " " << curDist;*/
    return getDist(dest);
}

unsigned int Dijkstra::getDist(NodeId node) {
    if (_validNodes.isValid(node))
        return _dist[node];
    else
        return UINT32_MAX;
}

    template<class T, class S, class C>
void Dijkstra::clearPQ(std::priority_queue<T, S, C> &q) {
    q = std::priority_queue<T, S, C>();
}

} // ch