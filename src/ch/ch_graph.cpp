#include "ch_graph.h"
#include "easyloggingpp/easylogging++.h"

#include <algorithm>
#include <stack>


namespace ch {

CHGraph::CHGraph(int nodesNum, std::vector<Edge> &edges, const std::vector<Rank> &ranks) {
    setData(nodesNum, edges, ranks);
}

int CHGraph::nodesCount() const {
    return _nodesNum;
}

const std::vector<Edge*>& CHGraph::inEdges() const {
    return _inEdges;
}

const std::vector<Edge*>& CHGraph::outEdges() const {
    return _outEdges;
}

const std::vector<Edge>& CHGraph::edges() const {
    return _edgesById;
}

EdgeId CHGraph::outGoingEdgesBeginIndex(NodeId node) const {
    return _outOffset[node];
}

EdgeId CHGraph::outGoingEdgesEndIndex(NodeId node) const {
    return _outOffset[node + 1];
}

EdgeId CHGraph::inGoingEdgesBeginIndex(NodeId node) const {
    return _inOffset[node];
}

EdgeId CHGraph::inGoingEdgesEndIndex(NodeId node) const {
    return _inOffset[node + 1];
}

void CHGraph::save(std::ofstream &stream) const {
    LOG(INFO) << "Saving ch graph...";

    stream << _nodesNum << std::endl;
    for (int i = 0; i < _ranks.size(); ++i) {
        stream << _ranks[i];
        if (i != _ranks.size() - 1)
            stream << " ";
    }
    stream << std::endl;

    for (auto& edge: _edgesById)
    {
        stream << edge.id << " " << edge.from << " " << edge.to << " " << edge.dist << " ";
        stream << edge.center << " " << edge.in << " " << edge.out << std::endl;
    }
    stream.close();

    LOG(INFO) << "CH Graph has been saved.";
}

void CHGraph::load(std::fstream &stream) {
    LOG(INFO) << "Loading ch graph...";

    int nodesNum;
    std::vector<Edge> edges;
    std::vector<Rank> ranks;

    std::string line;
    std::getline(stream, line);
    nodesNum = std::stoi(line);

    std::getline(stream, line);
    std::stringstream ranksStream(line);
    std::string segment;
    while (std::getline(ranksStream, segment, ' '))
    {
        Rank rank = std::stoi(segment);
        ranks.push_back(rank);
    }

    while (std::getline(stream, line))
    {
        std::stringstream edgeDescStream(line);

        Edge edge;
        std::getline(edgeDescStream, segment, ' ');
        edge.id = std::stoul(segment);

        std::getline(edgeDescStream, segment, ' ');
        edge.from = std::stoul(segment);

        std::getline(edgeDescStream, segment, ' ');
        edge.to = std::stoul(segment);

        std::getline(edgeDescStream, segment, ' ');
        edge.dist = std::stoul(segment);

        std::getline(edgeDescStream, segment, ' ');
        edge.center = std::stoul(segment);

        std::getline(edgeDescStream, segment, ' ');
        edge.in = std::stoul(segment);

        std::getline(edgeDescStream, segment, ' ');
        edge.out = std::stoul(segment);

        edges.push_back(edge);
    }

    setData(nodesNum, edges, ranks);
    LOG(INFO) << "CH Graph has been loaded.";
}

void CHGraph::setData(int nodesNum, std::vector<Edge>& edges, const std::vector<Rank>& ranks) {
    if (nodesNum != ranks.size())
    {
        LOG(ERROR) << "Failed loading CH graph: Length of ranks vector is not equal to the number of nodes.";
        return;
    }

    std::sort(edges.begin(), edges.end(), [](const Edge& edge1, const Edge& edge2) {
        return edge1.id < edge2.id;
    });

    for (EdgeId id = 0; id < edges.size(); ++id) {
        if (edges[id].id != id)
        {
            LOG(ERROR) << "Failed loading CH graph: incorrect edge id." << id << edges[id].id;
            return;
        }
    }

    _edgesById.clear();
    _inEdges.clear();
    _outEdges.clear();
    _inOffset.clear();
    _outOffset.clear();
    _ranks.clear();

    _nodesNum = nodesNum;
    _edgesById = std::move(edges);
    _ranks = ranks;


    _inOffset.resize(_nodesNum + 1, 0);
    _outOffset.resize(_nodesNum + 1, 0);

    for (auto & edge : _edgesById)
    {
        if (_ranks[edge.from] <= _ranks[edge.to])
            _outEdges.push_back(&edge);
        if (_ranks[edge.from] >= _ranks[edge.to])
            _inEdges.push_back(&edge);
    }

    std::sort(_outEdges.begin(), _outEdges.end(), [](const Edge* edge1, const Edge* edge2) {
        return edge1->from < edge2->from || (edge1->from == edge2->from && edge1->to < edge2->to);
    });
    std::sort(_inEdges.begin(), _inEdges.end(), [](const Edge* edge1, const Edge* edge2) {
        return edge1->to < edge2->to || (edge1->to == edge2->to && edge1->from < edge2->from);
    });

    for (const auto& edge: _outEdges)
        _outOffset[edge->from + 1] += 1;
    for (const auto& edge: _inEdges)
        _inOffset[edge->to + 1] += 1;

    for (int i = 1; i < _outOffset.size(); ++i)
        _outOffset[i] += _outOffset[i - 1];
    for (int i = 1; i < _inOffset.size(); ++i)
        _inOffset[i] += _inOffset[i - 1];
}

std::vector<EdgeId> CHGraph::unpack(const std::vector<EdgeId>& shortcutsPath) const {
    std::vector<EdgeId> path;

    for (const auto& shortcutId: shortcutsPath)
    {
        const auto& shortcut = _edgesById[shortcutId];
        if (shortcut.center == INVALID_NODE) {
            path.push_back(shortcutId);
            continue;
        }

        std::stack<EdgeId> stack;
        stack.push(shortcut.out);
        stack.push(shortcut.in);
        while (!stack.empty())
        {
            const auto edge = _edgesById[stack.top()];
            stack.pop();

            if (edge.center == INVALID_NODE) {
                path.push_back(edge.id);
                continue;
            }

            stack.push(edge.out);
            stack.push(edge.in);
        }
    }

    return path;
}

} // ch

