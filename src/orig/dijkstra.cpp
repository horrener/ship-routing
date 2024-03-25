#include "dijkstra.h"
#include "graph.h"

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

    std::fill(_dist.begin(), _dist.end(), INVALID_DIST);
    std::fill(_prev.begin(), _prev.end(), INVALID_EDGE);

    clearPQ(_heap);
}

QueryResult Dijkstra::run(NodeId source, NodeId dest, bool doLogging) {
    reset();

    if (doLogging)
        LOG(INFO) << "Starting dijkstra run between nodes " << source << " and " << dest;

    const auto nodes = _g->nodes();
    const auto edges = _g->edges();
    const auto offset = _g->offset();
    int poppedCount = 0;

    auto begin = std::chrono::steady_clock::now();

    _heap.push({0, source, static_cast<EdgeId>(INVALID_EDGE)});
    while (!_heap.empty())
    {
        const auto element = _heap.top();
        _heap.pop();
        ++poppedCount;

        if (element.distance >= _dist[element.node])
            continue;

        _dist[element.node] = element.distance;
        _prev[element.node] = element.prev;

        EdgeId startIndex = offset[element.node];
        EdgeId endIndex = offset[element.node + 1];

        for (EdgeId i = startIndex; i < endIndex; ++i)
        {
            Distance alt = element.distance + _edgeDist[i];
            if (alt < _dist[_edgeTo[i]])
                _heap.push({alt, _edgeTo[i], i});
        }

        if (element.node == dest)
            break;
    }

    auto end = std::chrono::steady_clock::now();
    long time = std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count();

    std::vector<EdgeId> path;
    EdgeId current = _prev[dest];
    while (current != INVALID_EDGE)
    {
        path.push_back(current);
        current = _prev[edges[current].from];
    }
    std::reverse(path.begin(), path.end());

    if (doLogging)
        LOG(INFO) << "Dijkstra run has finished. Resulting path contains of " << path.size() << " edges, running time(ms): " << time;

    return {path, poppedCount, _dist[dest], time};
}

template<class T, class S, class C>
void Dijkstra::clearPQ(std::priority_queue<T, S, C> &q) {
    q = std::priority_queue<T, S, C>();
}
