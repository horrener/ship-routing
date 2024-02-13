#ifndef SHIP_ROUTING_GRAPH_H
#define SHIP_ROUTING_GRAPH_H

#include <unordered_map>
#include <vector>
#include <string>
#include <fstream>


using NodeId = unsigned int;
using EdgeId = unsigned int;

struct Node {
    NodeId id;
    double lon;
    double lat;
};

struct Edge {
    EdgeId id;
    NodeId from;
    NodeId to;
    unsigned int dist;
};

bool operator == (Edge const & left, Edge const & right);

class Graph {
public:
    Graph(const std::vector<Node>& nodes, const std::vector<Edge>& edges);
    Graph() = default;

    [[nodiscard]] std::vector<Node> nodes() const;
    [[nodiscard]] std::vector<Edge> edges() const;
    [[nodiscard]] std::vector<EdgeId> offset() const;

    [[nodiscard]] EdgeId outgoingEdgesStartIndex(NodeId node) const;
    [[nodiscard]] EdgeId outgoingEdgesEndIndex(NodeId node) const;

    [[nodiscard]] int nodesCount() const;
    [[nodiscard]] int edgesCount() const;

    void save(std::ofstream& stream) const;
    void load(std::fstream& stream);

private:
    void clear();
    void setData(const std::vector<Node>& nodes, const std::vector<Edge>& edges);

    std::vector<Node> _nodes;
    std::vector<Edge> _edges;
    std::vector<EdgeId> _offset;
};

#endif //SHIP_ROUTING_GRAPH_H
