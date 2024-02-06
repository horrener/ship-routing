#include "dijkstra.h"

#include <cmath>
#include <chrono>
#include "easyloggingpp/easylogging++.h"


Dijkstra::Dijkstra(Graph *g) {
    _g = g;
    reset();

    const auto edges = _g->edges();
    _edgeDist.resize(edges.size());
    _edgeFrom.resize(edges.size());
    _edgeTo.resize(edges.size());
    for (int i = 0; i < edges.size(); ++i)
    {
        _edgeTo[i] = edges[i].to;
        _edgeFrom[i] = edges[i].from;
        _edgeDist[i] = edges[i].dist;
    }
}

void Dijkstra::reset() {
    _dist.resize(_g->nodesCount());
    _prev.resize(_g->nodesCount());

    std::fill(_dist.begin(), _dist.end(), INT32_MAX);
    std::fill(_prev.begin(), _prev.end(), -1);

    clearPQ(_heap);
}

std::vector<int> Dijkstra::run(NodeId source, NodeId dest, long &time, bool doLogging) {
    reset();

    if (doLogging)
        LOG(INFO) << "Starting dijkstra run between nodes " << source << " and " << dest;

    const auto nodes = _g->nodes();
    const auto edges = _g->edges();
    const auto offset = _g->offset();

    auto begin = std::chrono::steady_clock::now();

    _heap.push({0, source, source});
    while (!_heap.empty())
    {
        const auto element = _heap.top();
        _heap.pop();

        if (element.distance >= _dist[element.node])
            continue;

        _dist[element.node] = element.distance;
        _prev[element.node] = element.prev;

        EdgeId startIndex = offset[element.node];
        EdgeId endIndex = offset[element.node + 1];

        for (EdgeId i = startIndex; i < endIndex; ++i)
        {
            unsigned int alt = element.distance + _edgeDist[i];
            if (alt < _dist[_edgeTo[i]])
                _heap.push({alt, _edgeTo[i], element.node});
        }

        if (element.node == dest)
            break;
    }

    auto end = std::chrono::steady_clock::now();
    time = std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count();

    std::vector<int> path;
    NodeId target = dest;
    while (target != -1)
    {
        path.push_back(target);
        if (target == _prev[target])
            break;
        else
            target = _prev[target];
    }

    if (doLogging)
        LOG(INFO) << "Dijkstra run has finished. Resulting path contains of " << path.size() << " nodes, running time(ms): " << time;

    return path;
}

template<class T, class S, class C>
void Dijkstra::clearPQ(std::priority_queue<T, S, C> &q) {
    q = std::priority_queue<T, S, C>();
}
