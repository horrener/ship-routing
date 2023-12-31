#include "dijkstra.h"
#include "graph.h"

#include <cmath>
#include <chrono>
#include "easyloggingpp/easylogging++.h"

Dijkstra::Dijkstra(Graph *g) {
    _g = g;
    reset();
}

void Dijkstra::reset() {
    _dist.resize(_g->nodesCount());
    _prev.resize(_g->nodesCount());

    std::fill(_dist.begin(), _dist.end(), INFINITY);
    std::fill(_prev.begin(), _prev.end(), nullptr);

    clearPQ(_heap);
}

std::vector<int> Dijkstra::run(int sourceId, int destId, long &time, bool doLogging) {
    reset();

    if (doLogging)
        LOG(INFO) << "Starting dijkstra run between nodes " << sourceId << " and " << destId;

    auto* source = _g->at(sourceId);
    auto* dest = _g->at(destId);

    auto begin = std::chrono::steady_clock::now();

    _heap.push({0, source, nullptr});
    while (!_heap.empty())
    {
        auto& element = _heap.top();
        double distance = element.distance;
        auto* node = element.node;
        auto* prevNode = element.prev;
        _heap.pop();
        if (distance >= _dist[node->id()])
            continue;

        _dist[node->id()] = distance;
        _prev[node->id()] = prevNode;

        for (const auto& elem: node->destinations())
        {
            double alt = distance + elem.second;
            if (alt < _dist[elem.first->id()])
            {
                _heap.push({alt, elem.first, node});
            }
        }

        if (node->id() == destId)
            break;
    }

    auto end = std::chrono::steady_clock::now();
    time = std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count();

    std::vector<int> path;
    Node* target = dest;
    while (target)
    {
        path.push_back(target->id());
        target = _prev[target->id()];
    }

    if (doLogging)
        LOG(INFO) << "Dijkstra run has finished. Resulting path contains of " << path.size() << " nodes, running time(ms): " << time;

    return path;
}

template<class T, class S, class C>
void Dijkstra::clearPQ(std::priority_queue<T, S, C> &q) {
    q = std::priority_queue<T, S, C>();
}
