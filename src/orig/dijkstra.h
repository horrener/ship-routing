#ifndef SHIP_ROUTING_DIJKSTRA_H
#define SHIP_ROUTING_DIJKSTRA_H

#include <vector>
#include <queue>
#include "query_result.h"


class Graph;

class Dijkstra {

    struct HeapElement {
        Distance distance;
        NodeId node;
        EdgeId prev;
    };

    struct CompareHeapElement {
        bool operator()(const HeapElement& left, const HeapElement& right) {
            return left.distance > right.distance;
        }
    };

public:
    explicit Dijkstra(Graph* g);

    QueryResult run(NodeId source, NodeId dest, bool doLogging = true);
private:
    void reset();

    template <class T, class S, class C>
    void clearPQ(std::priority_queue<T, S, C>& q);

    Graph* _g = nullptr;
    std::vector<Distance> _dist;
    std::vector<EdgeId> _prev;

    std::vector<NodeId> _edgeFrom;
    std::vector<NodeId> _edgeTo;
    std::vector<Distance> _edgeDist;

    std::priority_queue<HeapElement, std::vector<HeapElement>, CompareHeapElement> _heap;
};

#endif //SHIP_ROUTING_DIJKSTRA_H
