#include "independent_set_contractor.h"
#include "orig/graph.h"
#include "ch_graph.h"
#include "easyloggingpp/easylogging++.h"

#include <algorithm>


namespace ch {

IndependentSetContractor::IndependentSetContractor(::Graph *g)
                        : Contractor(g)
                        , _uncontractedCoreSize(30000) {
}

void IndependentSetContractor::run() {
    for (NodeId id = 0; id < _nodesNum; ++id)
    {
        if (_ranks[id] != _currentRank)
            continue;

        _ranks[id] = INVALID_RANK;
        _isContracted[id] = false;
    }

    while (_contractedNum < (_nodesNum - _uncontractedCoreSize))
    {
        const auto I = getIndependentSet();

        std::vector<ContractInfo> contractedNodes;
        for (auto nodeId: I)
        {
            ContractInfo info;
            info.id = nodeId;
            info.relevance = INT32_MAX;
            contractedNodes.push_back(info);
        }

        findShortcutsInParallel(contractedNodes);
        for (auto& node: contractedNodes)
            node.relevance = node.shortcuts.size() - _interGraph.getInOutEdgesCount(node.id);

        std::sort(contractedNodes.begin(), contractedNodes.end(),
                  [](const ContractInfo& left, const ContractInfo& right) {
                      return left.relevance < right.relevance;
                  });

        for (int i = 0; i < contractedNodes.size() / 3; ++i)
        {
            ++_contractedNum;
            _isContracted[contractedNodes[i].id] = true;
            _ranks[contractedNodes[i].id] = _currentRank;

            _interGraph.disconnect(contractedNodes[i].id);

            for (auto& shortcut: contractedNodes[i].shortcuts)
            {
                shortcut.id = static_cast<EdgeId>(_originalGraph->edgesCount() + _shortcuts.size());
                _interGraph.addOrReplaceEdge(shortcut);
                _shortcuts.push_back(shortcut);
            }
        }

        LOG(INFO) << "Shortcuts size: " << _shortcuts.size() << " Contracted num: " << _contractedNum << " Edges count: " << _interGraph.edgesCount();
        ++_currentRank;
    }

    for (NodeId id = 0; id < _nodesNum; ++id)
    {
        if (_isContracted[id])
            continue;

        _ranks[id] = _currentRank;
        _isContracted[id] = true;
    }
}

std::vector<NodeId> IndependentSetContractor::getIndependentSet() const {
    std::vector<NodeId> I;
    I.reserve((_nodesNum - _contractedNum) / 3);
    std::vector<bool> isValid(_nodesNum, true);

    for (int id = 0; id < _nodesNum; ++id)
    {
        if (_isContracted[id] || !isValid[id])
            continue;

        I.push_back(id);
        for (const auto& outEdge: _interGraph.getOutEdges(id))
            isValid[outEdge.to] = false;
        for (const auto& inEdge: _interGraph.getInEdges(id))
            isValid[inEdge.from] = false;
    }

    return I;
}

void IndependentSetContractor::setUncontractedCoreSize(int uncontractedCoreSize) {
    _uncontractedCoreSize = uncontractedCoreSize;
}

} // ch


