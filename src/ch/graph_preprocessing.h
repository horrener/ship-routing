#ifndef SHIP_ROUTING_PREPROCESSING_H
#define SHIP_ROUTING_PREPROCESSING_H

#include "intermediate_graph.h"
#include "dijkstra.h"


class Graph;

namespace ch {


class GraphPreprocessing {

    struct ContractInfo {
        NodeId id;
        std::vector<Edge> introducedShortcuts;
        int relevance;
    };

public:
    explicit GraphPreprocessing(::Graph* g);

    void runContraction();
    void getCHGraph();

private:
    [[nodiscard]] std::vector<NodeId> getIndependentSet() const;
    void contractChunk(std::vector<ContractInfo>& contractedNodes, int beginIndex, int endIndex, Rank currentRank);
    void contract(Dijkstra& dijkstra, NodeId node, std::vector<Edge>& introducedShortcuts, Rank currentRank);

    ::Graph* _originalGraph;
    int _nodesNum;
    int _contractedNum;
    IntermediateGraph _interGraph;
    Dijkstra _dijkstra;

    std::vector<Rank> _ranks;
    std::vector<bool> _isContracted;
    std::vector<Edge> _shortcuts;
};


} // ch


#endif //SHIP_ROUTING_PREPROCESSING_H
