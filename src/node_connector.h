#ifndef SHIP_ROUTING_NODE_CONNECTOR_H
#define SHIP_ROUTING_NODE_CONNECTOR_H

#include <vector>

class Graph;
class Node;


class SimpleGrid {
    enum class Pole {
        South = 0,
        North = 1
    };

public:
    SimpleGrid();

    void insert(Node* node);
    std::vector<Node*> getSurroundingNodes(Node* node) const;

private:
    void getSurroundingNodesInCap(std::vector<Node*>& surroundingNodes, Node* node, Pole pole) const;
    void getSurroundingNodesInGrid(std::vector<Node*>& surroundingNodes, Node* node) const;

    [[nodiscard]] int getLonSegmentNum(Node* node) const;
    [[nodiscard]] int getLatSegmentNum(Node* node) const;

    std::vector<std::vector<std::vector<Node*>>> _nodes;
    std::vector<Node*> _northCapNodes;
    std::vector<Node*> _southCapNodes;
    int _gridStartLat = 85, _gridEndLat = -85;
    double _kLonSegmentSize = 0.5;
    double _kLatSegmentSize = 0.5;
    std::size_t _nLonSegments;
    std::size_t _nLatSegments;
};


class NodeConnector {
public:
    explicit NodeConnector(Graph* g);
    void run();

private:
    Graph* _g = nullptr;
};

#endif //SHIP_ROUTING_NODE_CONNECTOR_H
