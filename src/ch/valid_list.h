#ifndef SHIP_ROUTING_VALID_LIST_H
#define SHIP_ROUTING_VALID_LIST_H

#include <vector>

#include "intermediate_graph.h"


namespace ch {


class ValidList {
public:
    explicit ValidList(int _numNodes);

    [[nodiscard]] bool isValid(NodeId node) const;
    void setValid(NodeId node);
    void invalidateAll();

private:
    std::vector<unsigned int> _valids;
    unsigned int _validFlag;
};

} // ch

#endif //SHIP_ROUTING_VALID_LIST_H
