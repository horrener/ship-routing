#ifndef SHIP_ROUTING_NODE_GENERATOR_H
#define SHIP_ROUTING_NODE_GENERATOR_H

#include <vector>
#include <list>

#include "preprocessing.h"


struct Node;

struct PrepEdge {
    preprocessing::Point source;
    preprocessing::Point dest;
};

using Edges = std::vector<PrepEdge>;
using CoastlineEdges = std::vector<Edges>;

class ColumnGrid {
    using SegmentVector = std::vector<CoastlineEdges>;
public:
    ColumnGrid();

    void insert(const preprocessing::Coastline& coastline);
    [[nodiscard]] CoastlineEdges getCoastlineEdges(double lon) const;

private:
    void addEdgeToMap(int segmentIndex, const PrepEdge& edge,
                      std::vector<bool>& isCoastlineAddedToSegment);
    [[nodiscard]] int getLonSegmentNum(double lon) const;

    int _nLonSegments;
    SegmentVector _mapLonSegments;
};


class NodeGenerator {
public:
    NodeGenerator() = default;

    void setCoastlines(const preprocessing::Coastlines& coastlines);
    std::vector<Node> run(int nodesNum);

private:
    [[nodiscard]] static bool rayIntersectsEdge(const preprocessing::Point& point, const PrepEdge& edge);
    static bool pointLiesWithinCoastline(const preprocessing::Point& point, const CoastlineEdges& coastlineEdges);
    static preprocessing::Point getRandomPoint();

    ColumnGrid _grid;
};

#endif //SHIP_ROUTING_NODE_GENERATOR_H
