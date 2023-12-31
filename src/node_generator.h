#ifndef SHIP_ROUTING_NODE_GENERATOR_H
#define SHIP_ROUTING_NODE_GENERATOR_H

#include <vector>
#include <list>

#include "preprocessing.h"

class Graph;


struct Edge {
    preprocessing::Point source;
    preprocessing::Point dest;
};

using Edges = std::vector<Edge>;
using CoastlineEdges = std::vector<Edges>;

class ColumnGrid {
    using SegmentVector = std::vector<CoastlineEdges>;
public:
    ColumnGrid();

    void insert(const preprocessing::Coastline& coastline);
    [[nodiscard]] CoastlineEdges getCoastlineEdges(double lon) const;

private:
    void addEdgeToMap(int segmentIndex, const Edge& edge,
                      std::vector<bool>& isCoastlineAddedToSegment);
    [[nodiscard]] int getLonSegmentNum(double lon) const;

    int _nLonSegments;
    SegmentVector _mapLonSegments;
};


class NodeGenerator {
public:
    NodeGenerator() = default;

    void setCoastlines(const preprocessing::Coastlines& coastlines);
    void run(int nodesNum, Graph* g);

private:
    [[nodiscard]] static bool rayIntersectsEdge(const preprocessing::Point& point, const Edge& edge);
    static bool pointLiesWithinCoastline(const preprocessing::Point& point, const CoastlineEdges& coastlineEdges);
    static preprocessing::Point getRandomPoint();

    ColumnGrid _grid;
};

#endif //SHIP_ROUTING_NODE_GENERATOR_H
