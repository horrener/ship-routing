#ifndef SHIP_ROUTING_GRAPH_H
#define SHIP_ROUTING_GRAPH_H

#include "intermediate_graph.h"

#include <fstream>


namespace ch {

class Graph {
public:
    Graph(int nodesNum, const std::vector<Edge>& edges, const std::vector<Rank>& ranks);
    Graph() = default;

    [[nodiscard]] std::vector<Edge> edges() const;
    //[[nodiscard]] std::vector<EdgeId> offset() const;

    /*[[nodiscard]] EdgeId outgoingEdgesStartIndex(NodeId node) const;
    [[nodiscard]] EdgeId outgoingEdgesEndIndex(NodeId node) const;*/

    /*[[nodiscard]] int nodesCount() const;
    [[nodiscard]] int edgesCount() const;*/

    void save(std::ofstream& stream) const;
    void load(std::fstream& stream);

private:
    void clear();
    void setData(int nodesNum, const std::vector<Edge>& edges, const std::vector<Rank>& ranks);

    int _nodesNum;
    std::vector<Edge> _edges;
    std::vector<EdgeId> _offset;
    std::vector<Rank> _ranks;
};

} // ch

#endif //SHIP_ROUTING_GRAPH_H
