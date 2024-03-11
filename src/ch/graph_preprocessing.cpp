#include "graph_preprocessing.h"
#include "../graph.h"
#include "easyloggingpp/easylogging++.h"

#include <algorithm>
#include <thread>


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

    /*for (const auto& outEdge: _interGraph.getOutEdges(1069190))
        LOG(ERROR) << "outEdge: " << outEdge.from << " " << outEdge.to << " " << outEdge.dist;
    for (const auto& inEdge: _interGraph.getInEdges(1069190))
        LOG(ERROR) << "inEdge: " << inEdge.from << " " << inEdge.to << " " << inEdge.dist;*/


    /*for (const auto& outEdge: _interGraph.getOutEdges(2771762))
        LOG(ERROR) << "outEdge: " << outEdge.from << " " << outEdge.to << " " << outEdge.dist;
    for (const auto& inEdge: _interGraph.getInEdges(2771762))
        LOG(ERROR) << "inEdge: " << inEdge.from << " " << inEdge.to << " " << inEdge.dist;*/

    while (_contractedNum < _nodesNum)
    {
        const auto I = getIndependentSet();

        /*for (int nodeId: I)
        {
            for (const auto& outEdge: _interGraph.getOutEdges(nodeId))
                if (_isContracted[outEdge.to])
                {
                    LOG(ERROR) << _interGraph.getInOutEdgesCount(outEdge.to);
                }
            for (const auto& inEdge: _interGraph.getInEdges(nodeId))
                if (_isContracted[inEdge.from])
                    LOG(ERROR) << _interGraph.getInOutEdgesCount(inEdge.from);
        }*/

        std::vector<ContractInfo> contractedNodes;
        contractedNodes.reserve(I.size());
        for (auto nodeId: I)
        {
            ContractInfo info;
            info.id = nodeId;
            info.introducedShortcuts.reserve(10);
            info.relevance = INT32_MAX;
            contractedNodes.push_back(info);
        }

        /*std::vector<ContractInfo> contractedNodes1;
        contractedNodes1.reserve(I.size());
        for (auto& info: contractedNodes)
        {
            ContractInfo info1;
            info1.id = info.id;
            info1.introducedShortcuts.reserve(10);
            info1.relevance = INT32_MAX;
            contractedNodes1.push_back(info1);
        }*/

        /*int count = 0;
        for (auto& node: contractedNodes)
        {
            ++count;
            if (count % 100000 == 0)
                LOG(INFO) << count;
            contract(_dijkstra, node.id, node.introducedShortcuts, currentRank);
            //LOG(INFO) << node.introducedShortcuts.size();
        }

        for (auto& node: contractedNodes)
            node.relevance = node.introducedShortcuts.size() - _interGraph.getInOutEdgesCount(node.id);*/

        std::vector<std::thread> threads(8);
        int beginIndex, endIndex;
        int chunkSize = contractedNodes.size() / threads.size();
        for (std::size_t i = 0; i < threads.size(); ++i)
        {
            beginIndex = i * chunkSize;
            endIndex = beginIndex + chunkSize;
            if (i == threads.size() - 1)
                endIndex += contractedNodes.size() % threads.size();

            threads[i] = std::thread(&GraphPreprocessing::contractChunk, this,
                                     std::ref(contractedNodes), beginIndex, endIndex, currentRank);
        }

        for (auto& thr: threads)
            thr.join();

        /*if (contractedNodes.size() != contractedNodes1.size())
            LOG(ERROR) << "ERROR SIZE";

        for (int i = 0; i < contractedNodes.size(); ++i)
        {
            if (contractedNodes[i].id != contractedNodes1[i].id)
                LOG(ERROR) << "ERROR ID";
            //LOG(ERROR) << contractedNodes1[i].introducedShortcuts.size();
            if (contractedNodes[i].introducedShortcuts.size() != contractedNodes1[i].introducedShortcuts.size())
                LOG(ERROR) << "ERROR SIZE SHORTCUTS";
            for (int j = 0; j < contractedNodes1[i].introducedShortcuts.size(); ++j)
            {
                auto& shortcut1 = contractedNodes1[i].introducedShortcuts[j];
                auto& shortcut = contractedNodes[i].introducedShortcuts[j];
                if (shortcut1.from != shortcut.from || shortcut1.to != shortcut.to
                || shortcut1.id != shortcut.id || shortcut1.dist != shortcut.dist
                || shortcut1.center != shortcut.center || shortcut1.in != shortcut.in
                || shortcut1.out != shortcut.out)
                    LOG(ERROR) << "NOT THE SAME";
            }
        }*/

        for (auto& node: contractedNodes)
            node.relevance = node.introducedShortcuts.size() - _interGraph.getInOutEdgesCount(node.id);
        std::sort(contractedNodes.begin(), contractedNodes.end(),
                  [](const ContractInfo& left, const ContractInfo& right) {
                      return left.relevance < right.relevance;
                  });

        for (int i = 0; i < contractedNodes.size() / 2; ++i)
        {
            ++_contractedNum;
            _isContracted[contractedNodes[i].id] = true;
            _ranks[contractedNodes[i].id] = currentRank;

            _interGraph.disconnect(contractedNodes[i].id);
            /*if (_interGraph.getInOutEdgesCount(contractedNodes[i].id) != 0)
                LOG(ERROR) << "WTF ";*/

            for (auto& shortcut: contractedNodes[i].introducedShortcuts)
            {
                shortcut.id = static_cast<EdgeId>(_originalGraph->edgesCount() + _shortcuts.size());
                /*if (_isContracted[shortcut.from] && _ranks[shortcut.from] != currentRank)
                    LOG(ERROR) << "NOT SAME FROM";
                if (_isContracted[shortcut.to] && _ranks[shortcut.to] != currentRank)
                    LOG(ERROR) << "NOT SAME TO";*/
                _interGraph.addOrReplaceEdge(shortcut);
                _shortcuts.push_back(shortcut);
            }
        }

        /*for (int id = 0; id < _nodesNum; ++id)
        {
            if (!_isContracted[id])
                continue;

            if (_interGraph.getInOutEdgesCount(id) != 0)
                LOG(ERROR) << "NE PORYADOK ";
        }

        for (int i = 0; i < contractedNodes.size() / 4; ++i)
        {
            if (_interGraph.getInOutEdgesCount(contractedNodes[i].id) != 0)
                LOG(ERROR) << "AFTER WTF " << _interGraph.getInOutEdgesCount(contractedNodes[i].id);
        }*/

        LOG(INFO) << "Shortcuts size: " << _shortcuts.size() << " Contracted num: " << _contractedNum << " Edges count: " << _interGraph.edgesCount() << " Current rank: " << currentRank;
        ++currentRank;
    }
}

void ch::GraphPreprocessing::contractChunk(std::vector<ContractInfo>& contractedNodes, int beginIndex, int endIndex, ch::Rank currentRank) {
    Dijkstra dijkstra(&_interGraph);

    for (int i = beginIndex; i < endIndex; ++i)
    {
        contract(dijkstra, contractedNodes[i].id, contractedNodes[i].introducedShortcuts, currentRank);
    }
}

void ch::GraphPreprocessing::contract(Dijkstra& dijkstra, NodeId node, std::vector<Edge> &introducedShortcuts, Rank currentRank) {
    std::vector<Edge> test;
    const auto& adjacentNodes = _interGraph.getInEdges(node);
    if (adjacentNodes.empty())
        return;

    for (int i = 0; i < adjacentNodes.size() - 1; ++i)
    {
        NodeId source = adjacentNodes[i].from;
        for (int j = i + 1; j < adjacentNodes.size(); ++j)
        {
            NodeId target = adjacentNodes[j].from;
            if (source == target)
                continue;
            //LOG(ERROR) << source << " " << target;

            unsigned int potentialShortcutDist = adjacentNodes[i].dist + adjacentNodes[j].dist;
            unsigned int minDistWithAvoid = dijkstra.findMinPathDistWithAvoid(source, target, node, currentRank, potentialShortcutDist);

            if (potentialShortcutDist < minDistWithAvoid)
            {
                Edge shortcut;
                shortcut.dist = potentialShortcutDist;
                shortcut.from = source;
                shortcut.to = target;
                shortcut.center = node;
                shortcut.in = adjacentNodes[i].id;
                shortcut.out = adjacentNodes[j].id;
                introducedShortcuts.push_back(shortcut);

                Edge reverseShortcut;
                reverseShortcut.dist = potentialShortcutDist;
                reverseShortcut.from = target;
                reverseShortcut.to = source;
                reverseShortcut.center = node;
                reverseShortcut.in = adjacentNodes[j].id;
                reverseShortcut.out = adjacentNodes[i].id;
                introducedShortcuts.push_back(reverseShortcut);
            }
        }
    }

    /*struct Info {
        NodeId source;
        NodeId target;
        unsigned int minDistWithAvoid;
        unsigned int potentialShortcutDist;
    };
    std::vector<Info> infos;
    for (const auto& inEdge: _interGraph.getInEdges(node))
        for (const auto& outEdge: _interGraph.getOutEdges(node))
        {
            NodeId source = inEdge.from;
            NodeId target = outEdge.to;
            if (source == target)
                continue;

            unsigned int potentialShortcutDist = inEdge.dist + outEdge.dist;
            unsigned int minDistWithAvoid = _dijkstra.findMinPathDistWithAvoid(source, target, node, currentRank, potentialShortcutDist);

            Info info{};
            info.source = source;
            info.target = target;
            info.minDistWithAvoid = minDistWithAvoid;
            info.potentialShortcutDist = potentialShortcutDist;
            infos.push_back(info);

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
        }*/

    /*std::sort(introducedShortcuts.begin(), introducedShortcuts.end(),
              [](const Edge& left, const Edge& right) {
                  return left.from < right.from || (left.from == right.from && left.to < right.to);
              });
    std::sort(test.begin(), test.end(),
              [](const Edge& left, const Edge& right) {
                  return left.from < right.from || (left.from == right.from && left.to < right.to);
              });
    bool error = false;
    for (int i = 0; i < introducedShortcuts.size(); ++i)
    {
        if (introducedShortcuts[i].from != test[i].from || introducedShortcuts[i].to != test[i].to)
        {
            error = true;
        }
    }

    if (error)
    {
        LOG(ERROR) << "NEW";
        for (const auto& edge: introducedShortcuts)
            LOG(ERROR) << edge.from << " " << edge.to;
        LOG(ERROR) << " ";
        for (const auto& edge: test)
            LOG(ERROR) << edge.from << " " << edge.to;
    }*/

    //LOG(ERROR) << test.size() << " " << introducedShortcuts.size();
    /*if (test.size() != introducedShortcuts.size())
    {
        for (const auto& edge: introducedShortcuts)
        {
            LOG(ERROR) << edge.from << " " << edge.to;
        }
        LOG(ERROR) << test.size() << " " << introducedShortcuts.size();
    }
    //LOG(ERROR) << " ";

    if (introducedShortcuts.size() % 2 == 1)
    {
        for (const auto& info: infos)
            LOG(ERROR) << info.source << " " << info.target << " " << info.minDistWithAvoid << " " << info.potentialShortcutDist;

        for (const auto& edge: introducedShortcuts)
        {
            LOG(ERROR) << edge.from << " " << edge.to;
        }
    }*/

    //LOG(ERROR) << " ";
}

void ch::GraphPreprocessing::getCHGraph() {

}

std::vector<NodeId> ch::GraphPreprocessing::getIndependentSet() const {
    std::vector<NodeId> I;
    I.reserve((_nodesNum - _contractedNum) / 3);
    std::vector<bool> isValid(_nodesNum, true);

    //std::vector<bool> inList(_nodesNum, false);

    for (int id = 0; id < _nodesNum; ++id)
    {
        if (_isContracted[id] || !isValid[id])
            continue;

        I.push_back(id);
        for (const auto& outEdge: _interGraph.getOutEdges(id))
            isValid[outEdge.to] = false;
        for (const auto& inEdge: _interGraph.getInEdges(id))
            isValid[inEdge.from] = false;

        //inList[id] = true;
    }

    /*for (auto id: I)
    {
        for (const auto& outEdge: _interGraph.getOutEdges(id)) {
            if (inList[outEdge.to])
                LOG(ERROR) << " IN DA LIST";
        }

        for (const auto& inEdge: _interGraph.getInEdges(id)) {
            if (inList[inEdge.from])
                LOG(ERROR) << " IN DA LIST";
        }
    }*/

    return I;
}
