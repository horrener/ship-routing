#ifndef SHIP_ROUTING_INDEPENDENT_SET_CONTRACTOR_H
#define SHIP_ROUTING_INDEPENDENT_SET_CONTRACTOR_H

#include "contractor.h"

namespace ch {

class IndependentSetContractor : public Contractor {

public:
    explicit IndependentSetContractor(::Graph* g);

    void run() override;

private:
    [[nodiscard]] std::vector<NodeId> getIndependentSet() const;
};

} // ch


#endif //SHIP_ROUTING_INDEPENDENT_SET_CONTRACTOR_H
