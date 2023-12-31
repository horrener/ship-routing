#ifndef SHIP_ROUTING_GRAPH_H
#define SHIP_ROUTING_GRAPH_H

#include <unordered_map>
#include <vector>
#include <string>
#include <fstream>


class Node {
public:
    Node(int id, double lat, double lon) : _id(id), _lat(lat), _lon(lon) {}

    [[nodiscard]] double lat() const { return _lat; }
    [[nodiscard]] double lon() const { return _lon; }
    [[nodiscard]] int id() const { return _id; }

    void addDestination(Node* dest, double distance) {
        if (_destinations.find(dest) != _destinations.end()) {
            return;
        }

        _destinations[dest] = distance;
    }
    [[nodiscard]] std::unordered_map<Node*, double> destinations() const { return _destinations; }

private:
    double _lat, _lon;
    int _id;
    std::unordered_map<Node*, double> _destinations;
};


class Graph {
public:
    Graph() = default;
    ~Graph();

    [[nodiscard]] std::vector<Node*> nodes() const;

    void addNode(double lat, double lon);
    [[nodiscard]] Node* at(int id) const;

    [[nodiscard]] int nodesCount() const;

    void save(std::ofstream& stream) const;
    void load(std::fstream& stream);

    void clear();

private:
    std::vector<Node*> _nodes;

};

#endif //SHIP_ROUTING_GRAPH_H
