#ifndef SHIP_ROUTING_SINGLE_CONTRACTION_H
#define SHIP_ROUTING_SINGLE_CONTRACTION_H

#include "contractor.h"


namespace ch {


class SingleContractor : public Contractor {
public:
    enum class PriorityTerm {
        E = 0,
        ED = 1
    };

    explicit SingleContractor(::Graph* g, PriorityTerm priorityTerm);

    void run() override;

private:
    void refillQueue();
    void calcHeuristic(ContractInfo& info);

    Dijkstra _dijkstra;
    std::priority_queue<ContractInfo, std::vector<ContractInfo>, CompareContractInfo> _queue;
    std::vector<int> _deletedNeighbours;
    PriorityTerm _priorityTerm;
};


} // ch


#endif //SHIP_ROUTING_SINGLE_CONTRACTION_H
