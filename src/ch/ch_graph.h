#ifndef SHIP_ROUTING_CH_GRAPH_H
#define SHIP_ROUTING_CH_GRAPH_H

#include "intermediate_graph.h"

#include <fstream>


namespace ch {

class CHGraph {
public:
    CHGraph(int nodesNum, std::vector<Edge>& edges, const std::vector<Rank>& ranks);
    CHGraph() = default;

    [[nodiscard]] const std::vector<Edge*>& inEdges() const;
    [[nodiscard]] const std::vector<Edge*>& outEdges() const;
    [[nodiscard]] const std::vector<Edge>& edges() const;

    [[nodiscard]] EdgeId outGoingEdgesBeginIndex(NodeId node) const;
    [[nodiscard]] EdgeId outGoingEdgesEndIndex(NodeId node) const;
    [[nodiscard]] EdgeId inGoingEdgesBeginIndex(NodeId node) const;
    [[nodiscard]] EdgeId inGoingEdgesEndIndex(NodeId node) const;

    [[nodiscard]] int nodesCount() const;

    void save(std::ofstream& stream) const;
    void load(std::fstream& stream);

    [[nodiscard]] std::vector<EdgeId> unpack(const std::vector<EdgeId>& shortcutsPath) const;

private:
    void setData(int nodesNum, std::vector<Edge>& edges, const std::vector<Rank>& ranks);

    int _nodesNum;
    std::vector<Edge> _edgesById;
    std::vector<Edge*> _inEdges;
    std::vector<Edge*> _outEdges;
    std::vector<EdgeId> _inOffset;
    std::vector<EdgeId> _outOffset;
    std::vector<Rank> _ranks;
};

} // ch

#endif //SHIP_ROUTING_CH_GRAPH_H
