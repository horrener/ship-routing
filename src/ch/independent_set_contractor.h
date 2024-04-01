#ifndef SHIP_ROUTING_INDEPENDENT_SET_CONTRACTOR_H
#define SHIP_ROUTING_INDEPENDENT_SET_CONTRACTOR_H

#include "contractor.h"

namespace ch {

class IndependentSetContractor : public Contractor {

public:
    explicit IndependentSetContractor(::Graph* g);

    void setUncontractedCoreSize(int uncontractedCoreSize);
    void run() override;

private:
    [[nodiscard]] std::vector<NodeId> getIndependentSet() const;

    int _uncontractedCoreSize;
};

} // ch


#endif //SHIP_ROUTING_INDEPENDENT_SET_CONTRACTOR_H
