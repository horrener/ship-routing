#ifndef SHIP_ROUTING_NODE_CONNECTOR_H
#define SHIP_ROUTING_NODE_CONNECTOR_H

#include <vector>

struct Node;
struct Edge;

class SimpleGrid {
    enum class Pole {
        South = 0,
        North = 1
    };

public:
    SimpleGrid();

    void insert(const Node& node);
    [[nodiscard]] std::vector<Node> getSurroundingNodes(const Node& node) const;

private:
    void getSurroundingNodesInCap(std::vector<Node>& surroundingNodes, const Node& node, Pole pole) const;
    void getSurroundingNodesInGrid(std::vector<Node>& surroundingNodes, const Node& node) const;

    [[nodiscard]] int getLonSegmentNum(const Node& node) const;
    [[nodiscard]] int getLatSegmentNum(const Node& node) const;

    std::vector<std::vector<std::vector<Node>>> _nodes;
    std::vector<Node> _northCapNodes;
    std::vector<Node> _southCapNodes;
    int _gridStartLat = 85, _gridEndLat = -85;
    double _kLonSegmentSize = 0.5;
    double _kLatSegmentSize = 0.5;
    std::size_t _nLonSegments;
    std::size_t _nLatSegments;
};


class NodeConnector {
public:
    NodeConnector() = default;
    std::vector<Edge> run(const std::vector<Node>& nodes);
};

#endif //SHIP_ROUTING_NODE_CONNECTOR_H
