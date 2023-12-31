#ifndef SHIP_ROUTING_DIJKSTRA_H
#define SHIP_ROUTING_DIJKSTRA_H

#include <vector>
#include <queue>


class Graph;
class Node;


class Dijkstra {

    struct HeapElement {
        double distance;
        Node* node;
        Node* prev;
    };

    struct CompareHeapElement {
        bool operator()(const HeapElement& left,const HeapElement& right) {
            return left.distance > right.distance;
        }
    };

public:
    explicit Dijkstra(Graph* g);

    std::vector<int> run(int sourceId, int destId, long& time, bool doLogging = true);
private:
    void reset();

    template <class T, class S, class C>
    void clearPQ(std::priority_queue<T, S, C>& q);

    Graph* _g = nullptr;
    std::vector<double> _dist;
    std::vector<Node*> _prev;

    std::priority_queue<HeapElement, std::vector<HeapElement>, CompareHeapElement> _heap;
};

#endif //SHIP_ROUTING_DIJKSTRA_H
