#ifndef SHIP_ROUTING_DIJKSTRA_H
#define SHIP_ROUTING_DIJKSTRA_H

#include <vector>
#include <queue>

#include "intermediate_graph.h"
#include "valid_list.h"


namespace ch {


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
    explicit Dijkstra(IntermediateGraph* g);

    int findMinPathDistWithAvoid(NodeId source, NodeId dest, NodeId avoid, Rank currentRank);

private:
    void reset();
    unsigned int getDist(NodeId node);

    template <class T, class S, class C>
    void clearPQ(std::priority_queue<T, S, C>& q);

    IntermediateGraph* _g;
    std::vector<unsigned int> _dist;

    std::priority_queue<HeapElement, std::vector<HeapElement>, CompareHeapElement> _heap;

    NodeId _prevSource;
    Rank _prevRank;

    ValidList _validNodes;
    std::vector<bool> _visitedNodes;
};

} // ch

#endif //SHIP_ROUTING_DIJKSTRA_H
