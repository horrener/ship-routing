#include "single_contractor.h"
#include "orig/graph.h"
#include "easyloggingpp/easylogging++.h"


namespace ch {


SingleContractor::SingleContractor(::Graph* g, PriorityTerm priorityTerm)
                : Contractor(g)
                , _priorityTerm(priorityTerm)
                , _dijkstra(&_interGraph)
                , _deletedNeighbours(_nodesNum, 0) {
}

void SingleContractor::calcHeuristic(Contractor::ContractInfo &info) {
    int edgeDifference = info.shortcuts.size() - _interGraph.getInOutEdgesCount(info.id);
    if (_priorityTerm == PriorityTerm::E)
        info.relevance = edgeDifference;
    else if (_priorityTerm == PriorityTerm::ED)
        info.relevance = edgeDifference * 190 + _deletedNeighbours[info.id] * 120;
}

void SingleContractor::refillQueue() {
    _queue = std::priority_queue<ContractInfo, std::vector<ContractInfo>, CompareContractInfo>();

    std::vector<ContractInfo> toContract;
    for (NodeId id = 0; id < _nodesNum; ++id)
    {
        if (_isContracted[id])
            continue;

        ContractInfo info;
        info.id = id;
        toContract.push_back(info);
    }

    findShortcutsInParallel(toContract);

    for (auto& info: toContract)
    {
        calcHeuristic(info);
        _queue.push(info);
    }
}

void SingleContractor::run() {
    Rank currentRank = 1;

    refillQueue();

    while (!_queue.empty())
    {
        auto info = _queue.top();
        _queue.pop();

        ContractInfo newInfo;
        newInfo.id = info.id;
        contract(_dijkstra, newInfo.id, newInfo.shortcuts);
        calcHeuristic(newInfo);

        if (newInfo.relevance > info.relevance)
        {
            _queue.push(newInfo);
            continue;
        }

        ++_contractedNum;
        _isContracted[info.id] = true;
        _ranks[info.id] = currentRank;

        for (const auto& inEdge: _interGraph.getInEdges(info.id))
            ++_deletedNeighbours[inEdge.from];

        _interGraph.disconnect(info.id);

        for (auto& shortcut: newInfo.shortcuts)
        {
            shortcut.id = static_cast<EdgeId>(_originalGraph->edgesCount() + _shortcuts.size());
            _interGraph.addOrReplaceEdge(shortcut);
            _shortcuts.push_back(shortcut);
        }
        ++currentRank;

        if (_contractedNum % 100000 == 0
            || _contractedNum % 10000 == 0 && _contractedNum > 3600000)
            LOG(INFO) << "Shortcuts size: " << _shortcuts.size() << " Contracted num: " << _contractedNum << " Edges count: " << _interGraph.edgesCount();

        /*if (_contractedNum % 100000 == 0 && _contractedNum > 1000000
            || _contractedNum % 30000 == 0 && _contractedNum > 3600000)
            refillQueue();*/
    }
}

} // ch