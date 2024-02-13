#include "dijkstra.h"

#include <cmath>
#include <chrono>

#include "easyloggingpp/easylogging++.h"


namespace ch {


Dijkstra::Dijkstra(IntermediateGraph* g)
        : _g(g)
        , _dist(_g->nodesCount())
        , _prevRank(-1)
        , _prevSource(INVALID_NODE)
        , _validNodes(_g->nodesCount()) {
    reset();
}

void Dijkstra::reset() {
    clearPQ(_heap);
    _validNodes.invalidateAll();
}

int Dijkstra::findMinPathDistWithAvoid(NodeId source, NodeId dest, NodeId avoid, Rank currentRank) {
    if (currentRank != _prevRank || source != _prevSource)
        reset();

    _prevRank = currentRank;
    _prevSource = source;

    if (_validNodes.isValid(dest))
        return _dist[dest];

    bool found = false;
    int count = 0;
    int countMin = 0;
    unsigned int curDist = 0;
    _heap.push({0, source, source});
    while (!_heap.empty())
    {
        ++count;
        if (!found)
            ++countMin;

        const auto element = _heap.top();
        _heap.pop();

        if (element.distance >= getDist(element.node))
            continue;

        curDist = element.distance;
        _dist[element.node] = element.distance;
        _validNodes.setValid(element.node);

        for (const auto& edge: _g->getOutEdges(element.node))
        {
            if (edge.to == avoid)
                continue;

            unsigned int alt = element.distance + edge.dist;
            if (alt < getDist(edge.to))
            {
                _heap.push({alt, edge.to, element.node});
                if (edge.to == dest)
                    found = true;
            }
        }

        if (element.node == dest)
            break;
    }
    //LOG(INFO) << count << " " << countMin;
    if (count > 1000)
        LOG(INFO) << count << " " << countMin << " " << _dist[dest] << " " << found << " " << curDist;
    return _dist[dest];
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