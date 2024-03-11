#ifndef SHIP_ROUTING_INTERMEDIATE_H
#define SHIP_ROUTING_INTERMEDIATE_H

#define INVALID_EDGE (-1)
#define INVALID_NODE (-1)

#include <vector>

struct Edge;

namespace ch {

using NodeId = unsigned int;
using EdgeId = unsigned int;
using Rank = unsigned int;


struct Edge {
    EdgeId id{};
    NodeId from{};
    NodeId to{};
    unsigned int dist{};

    NodeId center = INVALID_NODE;
    EdgeId in = INVALID_EDGE;
    EdgeId out = INVALID_EDGE;
};


class IntermediateGraph {
public:
    IntermediateGraph(int nodesNum, const std::vector<::Edge>& edges);

    void addEdge(const Edge& edge);
    void addOrReplaceEdge(const Edge& edge);
    void disconnect(NodeId node);

    [[nodiscard]] const std::vector<Edge>& getOutEdges(NodeId id) const;
    [[nodiscard]] const std::vector<Edge>& getInEdges(NodeId id) const;
    [[nodiscard]] int getInOutEdgesCount(NodeId id) const;
    [[nodiscard]] int nodesCount() const;
    [[nodiscard]] int edgesCount() const;

private:
    bool replaceEdge(const Edge& edge);
    void removeEdge(const Edge& edge);
    void removeInEdge(const Edge& edge);
    void removeOutEdge(const Edge& edge);
    static void removeEdgeImpl(std::vector<Edge>& edges, const Edge& edge);

    std::vector<Rank> _ranks;
    std::vector<bool> _isContracted;
    std::vector<std::vector<Edge>> _outEdges;
    std::vector<std::vector<Edge>> _inEdges;
    int _nodesNum;
};


} // ch

#endif //SHIP_ROUTING_INTERMEDIATE_H
