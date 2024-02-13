#include "graph_preprocessing.h"
#include "../graph.h"
#include "easyloggingpp/easylogging++.h"

#include <algorithm>


ch::GraphPreprocessing::GraphPreprocessing(::Graph *g)
    : _originalGraph(g)
    , _nodesNum(g->nodesCount())
    , _contractedNum(0)
    , _ranks(_nodesNum, -1)
    , _isContracted(_nodesNum, false)
    , _interGraph(g->nodesCount(), g->edges())
    , _dijkstra(&_interGraph) {

}

void ch::GraphPreprocessing::runContraction() {
    Rank currentRank = 1;
    // TODO: edges count is incorrect
    // TODO: 0.01% goes to uncontracted core, to test
    while (_contractedNum < _nodesNum)
    {

        const auto I = getIndependentSet();

        struct ContractInfo {
            NodeId id;
            std::vector<Edge> introducedShortcuts;
            int relevance;
        };

        std::vector<ContractInfo> contractedNodes;
        contractedNodes.reserve(I.size());
        for (const auto& nodeId: I)
        {
            contractedNodes.push_back({nodeId, {}, INT32_MAX});
            contractedNodes.back().introducedShortcuts.reserve(10);
        }

        // 30 sec = 1000 contracted
        int count = 0;
        for (auto& node: contractedNodes)
        {
            ++count;
            if (count % 10000 == 0)
                LOG(INFO) << count;
            contract(node.id, node.introducedShortcuts, currentRank);
        }

        for (auto& node: contractedNodes)
            node.relevance = node.introducedShortcuts.size() - _interGraph.getInOutEdgesCount(node.id);

        std::sort(contractedNodes.begin(), contractedNodes.end(),
                  [](const ContractInfo& left, const ContractInfo& right) {
                      return left.relevance < right.relevance;
                  });

        for (int i = 0; i < contractedNodes.size() / 4; ++i)
        {
            ++_contractedNum;
            _isContracted[contractedNodes[i].id] = true;
            _ranks[contractedNodes[i].id] = currentRank;
            _shortcuts.insert(_shortcuts.end(),
                              contractedNodes[i].introducedShortcuts.begin(),
                              contractedNodes[i].introducedShortcuts.end());

            _interGraph.disconnect(contractedNodes[i].id);
            for (auto& shortcut: contractedNodes[i].introducedShortcuts)
            {
                shortcut.id = static_cast<EdgeId>(_originalGraph->edgesCount() + _shortcuts.size());
                _interGraph.addEdge(shortcut);
            }
        }

        ++currentRank;
    }
}

void ch::GraphPreprocessing::contract(NodeId node, std::vector<Edge> &introducedShortcuts, Rank currentRank) {
    for (const auto& inEdge: _interGraph.getInEdges(node))
        for (const auto& outEdge: _interGraph.getOutEdges(node))
        {
            NodeId source = inEdge.from;
            NodeId target = outEdge.to;
            if (source == target)
                continue;

            int minDistWithAvoid = _dijkstra.findMinPathDistWithAvoid(source, target, node, currentRank);
            int potentialShortcutDist = inEdge.dist + outEdge.dist;
            if (potentialShortcutDist < minDistWithAvoid)
            {
                Edge shortcut;
                shortcut.dist = potentialShortcutDist;
                shortcut.from = source;
                shortcut.to = target;
                shortcut.center = node;
                shortcut.in = inEdge.id;
                shortcut.out = outEdge.id;
                introducedShortcuts.push_back(shortcut);
            }
        }
}

void ch::GraphPreprocessing::getCHGraph() {

}

std::vector<NodeId> ch::GraphPreprocessing::getIndependentSet() const {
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
