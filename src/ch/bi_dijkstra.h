#ifndef SHIP_ROUTING_BI_DIJKSTRA_H
#define SHIP_ROUTING_BI_DIJKSTRA_H

#include <vector>
#include <queue>

#include "ch_graph.h"
#include "query_result.h"


namespace ch {

class BiDijkstra {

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
    explicit BiDijkstra(CHGraph* g);

    QueryResult run(NodeId source, NodeId dest, bool doStall = true, bool doLogging = true);

private:
    void reset();

    template <class T, class S, class C>
    void clearPQ(std::priority_queue<T, S, C>& q);

    CHGraph* _g = nullptr;
    std::vector<Distance> _distFwd;
    std::vector<Distance> _distBwd;
    std::vector<EdgeId> _prevFwd;
    std::vector<EdgeId> _prevBwd;
    std::vector<bool> _visitedNodesFwd;
    std::vector<bool> _visitedNodesBwd;

    std::priority_queue<HeapElement, std::vector<HeapElement>, CompareHeapElement> _heapFwd;
    std::priority_queue<HeapElement, std::vector<HeapElement>, CompareHeapElement> _heapBwd;
};

} // ch


#endif //SHIP_ROUTING_BI_DIJKSTRA_H
