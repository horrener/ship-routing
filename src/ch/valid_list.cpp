#include "valid_list.h"

#include <cstdint>


ch::ValidList::ValidList(int _numNodes) : _validFlag(1), _valids(_numNodes) {
    std::fill(_valids.begin(), _valids.end(), 0);
}

bool ch::ValidList::isValid(ch::NodeId node) const {
    return _valids[node] == _validFlag;
}

void ch::ValidList::setValid(ch::NodeId node) {
    _valids[node] = _validFlag;
}

void ch::ValidList::invalidateAll() {
    if (_validFlag == UINT32_MAX)
    {
        _validFlag = 1;
        std::fill(_valids.begin(), _valids.end(), 0);
    }
    else
        ++_validFlag;
}
