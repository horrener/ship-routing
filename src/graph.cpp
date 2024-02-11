#include "graph.h"
#include "easyloggingpp/easylogging++.h"

#include "nlohmann/json.hpp"

#include <algorithm>


Graph::Graph(const std::vector<Node> &nodes, const std::vector<Edge> &edges) {
    setData(nodes, edges);
}

void Graph::setData(const std::vector<Node> &nodes, const std::vector<Edge> &edges) {
    clear();
    _nodes = nodes;
    _edges = edges;

    _offset.resize(_nodes.size() + 1, 0);

    std::sort(_edges.begin(), _edges.end(), [](const Edge& edge1, const Edge& edge2) {
        return edge1.from < edge2.from;
    });
    for (int i = 0; i < _edges.size(); ++i)
        _edges[i].id = i;
    for (const auto& edge: _edges)
        _offset[edge.from + 1] += 1;
    for (int i = 1; i < _offset.size(); ++i)
        _offset[i] += _offset[i - 1];
}

std::vector<Node> Graph::nodes() const {
    return _nodes;
}

std::vector<Edge> Graph::edges() const {
    return _edges;
}

std::vector<EdgeId> Graph::offset() const {
    return _offset;
}

int Graph::nodesCount() const {
    return _nodes.size();
}

int Graph::edgesCount() const {
    return _edges.size();
}

EdgeId Graph::outgoingEdgesStartIndex(NodeId node) const {
    return _offset[node];
}

EdgeId Graph::outgoingEdgesEndIndex(NodeId node) const {
    return _offset[node + 1];
}

void Graph::save(std::ofstream& stream) const {
    stream << std::setprecision(12);

    LOG(INFO) << "Saving graph...";
    stream << nodesCount() << std::endl;
    for (auto& node: nodes())
        stream << node.id << " " << node.lat << " " << node.lon << std::endl;

    for (auto& edge: edges())
        stream << edge.from << " " << edge.to << " " << edge.dist << std::endl;

    stream.close();
    LOG(INFO) << "Graph has been saved.";
}

void Graph::load(std::fstream &stream) {
    LOG(INFO) << "Loading graph...";

    clear();
    std::vector<Node> nodes;
    std::vector<Edge> edges;

    std::string line;
    std::getline(stream, line);
    int size = std::stoi(line);
    nodes.reserve(size);

    for (auto i = 0; i < size; ++i)
    {
        std::getline(stream, line);
        std::stringstream nodeDescStream(line);
        std::string segment;

        std::getline(nodeDescStream, segment, ' ');
        std::getline(nodeDescStream, segment, ' ');
        double lat = std::stod(segment);

        std::getline(nodeDescStream, segment, ' ');
        double lon = std::stod(segment);

        nodes.push_back({static_cast<NodeId>(nodes.size()), lon, lat});
    }

    while (std::getline(stream, line))
    {
        std::stringstream edgeDescStream(line);
        std::string segment;

        std::getline(edgeDescStream, segment, ' ');
        int source = std::stoi(segment);

        std::getline(edgeDescStream, segment, ' ');
        int dest = std::stoi(segment);

        std::getline(edgeDescStream, segment, ' ');
        unsigned int distance = std::stoi(segment);

        edges.push_back({static_cast<EdgeId>(edges.size()), static_cast<NodeId>(source),
                         static_cast<NodeId>(dest), distance});
    }

    setData(nodes, edges);
    LOG(INFO) << "Graph has been loaded.";
}

void Graph::clear() {
    _nodes.clear();
    _edges.clear();
    _offset.clear();
}
