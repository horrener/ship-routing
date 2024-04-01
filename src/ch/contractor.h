#ifndef SHIP_ROUTING_CONTRACTOR_H
#define SHIP_ROUTING_CONTRACTOR_H

#include "intermediate_graph.h"
#include "dijkstra.h"

class Graph;

namespace ch {

class CHGraph;

class Contractor {

protected:
    struct ContractInfo {
        NodeId id;
        std::vector<Edge> shortcuts;
        int relevance;
    };

    struct CompareContractInfo {
        bool operator()(const ContractInfo& left, const ContractInfo& right) {
            return left.relevance > right.relevance;
        }
    };

public:
    explicit Contractor(::Graph* g);

    virtual void run() = 0;
    [[nodiscard]] CHGraph* getCHGraph() const;

protected:
    void findShortcutsInParallel(std::vector<ContractInfo>& contractedNodes);
    void contractChunk(std::vector<ContractInfo>& contractedNodes, int beginIndex, int endIndex);
    void contract(Dijkstra& dijkstra, NodeId node, std::vector<Edge>& shortcuts);

    ::Graph* _originalGraph;
    int _contractedNum;
    int _nodesNum;
    int _currentRank;
    IntermediateGraph _interGraph;

    std::vector<Rank> _ranks;
    std::vector<bool> _isContracted;
    std::vector<Edge> _shortcuts;
};


} // ch

#endif //SHIP_ROUTING_CONTRACTOR_H
