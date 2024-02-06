#ifndef SHIP_ROUTING_DIJKSTRA_H
#define SHIP_ROUTING_DIJKSTRA_H

#include <vector>
#include <queue>
#include "graph.h"


class Dijkstra {

    struct HeapElement {
        unsigned int distance;
        NodeId node;
        NodeId prev;
    };

    struct CompareHeapElement {
        bool operator()(const HeapElement& left, const HeapElement& right) {
            return left.distance > right.distance;
        }
    };

public:
    explicit Dijkstra(Graph* g);

    std::vector<int> run(NodeId source, NodeId dest, long& time, bool doLogging = true);
private:
    void reset();

    template <class T, class S, class C>
    void clearPQ(std::priority_queue<T, S, C>& q);

    Graph* _g = nullptr;
    std::vector<unsigned int> _dist;
    std::vector<NodeId> _prev;

    std::vector<NodeId> _edgeFrom;
    std::vector<NodeId> _edgeTo;
    std::vector<unsigned int> _edgeDist;

    std::priority_queue<HeapElement, std::vector<HeapElement>, CompareHeapElement> _heap;
};

#endif //SHIP_ROUTING_DIJKSTRA_H
