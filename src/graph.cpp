#include "graph.h"
#include "easyloggingpp/easylogging++.h"

#include "nlohmann/json.hpp"


std::vector<Node *> Graph::nodes() const {
    return _nodes;
}

void Graph::addNode(double lat, double lon) {
    _nodes.push_back(new Node{static_cast<int>(_nodes.size()), lat, lon});
}

Node *Graph::at(int id) const {
    return _nodes[id];
}

void Graph::save(std::ofstream& stream) const {
    stream << std::setprecision(12);

    LOG(INFO) << "Saving graph...";
    stream << nodes().size() << std::endl;
    for (const auto* node: nodes())
        stream << node->id() << " " << node->lat() << " " << node->lon() << std::endl;

    for (const auto* node: nodes())
        for (const auto& elem: node->destinations())
            stream << node->id() << " " << elem.first->id() << " " << elem.second << std::endl;

    stream.close();
    LOG(INFO) << "Graph has been saved.";
}

void Graph::load(std::fstream& stream) {
    clear();

    LOG(INFO) << "Loading graph...";
    std::string line;
    std::getline(stream, line);
    int size = std::stoi(line);
    _nodes.reserve(size);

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
        addNode(lat, lon);
    }

    while (std::getline(stream, line))
    {
        std::stringstream edgeDescStream(line);
        std::string segment;

        std::getline(edgeDescStream, segment, ' ');
        int sourceId = std::stoi(segment);
        auto* sourceNode = at(sourceId);

        std::getline(edgeDescStream, segment, ' ');
        int destId = std::stoi(segment);
        auto* destNode = at(destId);

        std::getline(edgeDescStream, segment, ' ');
        double distance = std::stod(segment);

        sourceNode->addDestination(destNode, distance);
    }

    LOG(INFO) << "Graph has been loaded.";
}

void Graph::clear() {
    for (auto* node: nodes())
        delete node;
    _nodes.clear();
}

int Graph::nodesCount() const {
    return _nodes.size();
}

Graph::~Graph() {
    clear();
}
