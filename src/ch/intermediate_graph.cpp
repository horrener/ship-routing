#include "intermediate_graph.h"
#include "../graph.h"

#include "easyloggingpp/easylogging++.h"

#include <algorithm>


ch::IntermediateGraph::IntermediateGraph(int nodesNum, const std::vector<::Edge> &edges)
    : _nodesNum(nodesNum)
    , _outEdges(nodesNum)
    , _inEdges(nodesNum)
    , _ranks(nodesNum, -1)
    , _isContracted(nodesNum, false) {
    for (auto& nodeOutEdges: _outEdges)
        nodeOutEdges.reserve(2);
    for (auto& nodeInEdges: _inEdges)
        nodeInEdges.reserve(2);

    for (const auto& plainEdge: edges)
    {
        Edge edge;
        edge.dist = plainEdge.dist;
        edge.from = plainEdge.from;
        edge.to = plainEdge.to;

        _outEdges[edge.from].push_back(edge);
        _inEdges[edge.to].push_back(edge);
    }

    /*int inEdgesCount = 0;
    int outEdgesCount = 0;
    for (const auto& inEdge_: _inEdges)
        inEdgesCount += inEdge_.size();
    for (const auto& outEdge_: _outEdges)
        outEdgesCount += outEdge_.size();
    LOG(INFO) << inEdgesCount / _inEdges.size() << " " << outEdgesCount / _outEdges.size();*/
}

void ch::IntermediateGraph::addEdge(const ch::Edge &edge) {
    _outEdges[edge.from].push_back(edge);
    _inEdges[edge.to].push_back(edge);
}

void ch::IntermediateGraph::removeEdge(const ch::Edge &edge) {
    removeInEdge(edge);
    removeOutEdge(edge);
}

void ch::IntermediateGraph::removeInEdge(const ch::Edge &edge) {
    removeEdgeImpl(_inEdges[edge.to], edge);
}

void ch::IntermediateGraph::removeOutEdge(const ch::Edge &edge) {
    removeEdgeImpl(_outEdges[edge.from], edge);
}

void ch::IntermediateGraph::removeEdgeImpl(std::vector<Edge>& edges, const ch::Edge& edge) {
    auto it = std::find_if(edges.begin(),edges.end(), [&edge](const Edge& considering) {
        return considering.id == edge.id;
    });
    if (it == edges.end()) {
        LOG(ERROR) << "removeEdge(): unknown edge requested for remove";
        return;
    }

    int index = it - edges.begin();
    std::swap(edges[index], edges.back());
    edges.pop_back();
}

const std::vector<ch::Edge> &ch::IntermediateGraph::getInEdges(NodeId id) const {
    return _inEdges[id];
}

const std::vector<ch::Edge> &ch::IntermediateGraph::getOutEdges(NodeId id) const {
    return _outEdges[id];
}

int ch::IntermediateGraph::nodesCount() const {
    return _nodesNum;
}

int ch::IntermediateGraph::getInOutEdgesCount(NodeId id) const {
    return _inEdges[id].size() + _outEdges[id].size();
}

void ch::IntermediateGraph::disconnect(NodeId node) {
    for (const auto& edge: getInEdges(node))
        removeEdge(edge);
    for (const auto& edge: getOutEdges(node))
        removeEdge(edge);
}
