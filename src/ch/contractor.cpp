#include "contractor.h"
#include "orig/graph.h"
#include "ch_graph.h"
#include "easyloggingpp/easylogging++.h"

#include <algorithm>
#include <thread>


namespace ch {


Contractor::Contractor(::Graph *g)
        : _originalGraph(g)
        , _contractedNum(0)
        , _currentRank(1)
        , _nodesNum(g->nodesCount())
        , _ranks(g->nodesCount(), INVALID_RANK)
        , _isContracted(g->nodesCount(), false)
        , _interGraph(g->nodesCount(), g->edges()) {
}

CHGraph *Contractor::getCHGraph() const {
    std::vector<Edge> edges;
    const auto originalEdges = _originalGraph->edges();
    for (const auto& plainEdge: originalEdges)
    {
        Edge edge;
        edge.dist = plainEdge.dist;
        edge.from = plainEdge.from;
        edge.to = plainEdge.to;
        edge.id = plainEdge.id;

        edges.push_back(edge);
    }

    edges.insert(edges.end(), _shortcuts.begin(), _shortcuts.end());

    return new CHGraph(_originalGraph->nodesCount(), edges, _ranks);
}

void Contractor::findShortcutsInParallel(std::vector<ContractInfo> &contractedNodes) {
    std::vector<ContractInfo> test(contractedNodes);
    std::vector<std::thread> threads(7);
    int beginIndex, endIndex;
    int chunkSize = contractedNodes.size() / threads.size();
    for (std::size_t i = 0; i < threads.size(); ++i)
    {
        beginIndex = i * chunkSize;
        endIndex = beginIndex + chunkSize;
        if (i == threads.size() - 1)
            endIndex += contractedNodes.size() % threads.size();

        threads[i] = std::thread(&Contractor::contractChunk, this,
                                 std::ref(contractedNodes), beginIndex, endIndex);
    }

    for (auto& thr: threads)
        thr.join();
}

void Contractor::contractChunk(std::vector<ContractInfo> &contractedNodes, int beginIndex, int endIndex) {
    Dijkstra dijkstra(&_interGraph);

    for (int i = beginIndex; i < endIndex; ++i)
        contract(dijkstra, contractedNodes[i].id, contractedNodes[i].shortcuts);
}

void Contractor::contract(Dijkstra &dijkstra, NodeId node, std::vector<Edge> &shortcuts) {
    const auto& inEdges = _interGraph.getInEdges(node);
    const auto& outEdges = _interGraph.getOutEdges(node);

    for (const auto& inEdge: inEdges) {
        NodeId source = inEdge.from;
        for (const auto& outEdge: outEdges) {
            NodeId target = outEdge.to;
            if (source == target)
                continue;

            Distance potentialShortcutDist = inEdge.dist + outEdge.dist;
            Distance minDistWithAvoid = dijkstra.findMinPathDistWithAvoid(source, target,
                                                                          node, potentialShortcutDist);

            if (potentialShortcutDist < minDistWithAvoid)
            {
                Edge shortcut;
                shortcut.dist = potentialShortcutDist;
                shortcut.from = source;
                shortcut.to = target;
                shortcut.center = node;
                shortcut.in = inEdge.id;
                shortcut.out = outEdge.id;
                shortcuts.push_back(shortcut);
            }
        }
    }
}

} // ch