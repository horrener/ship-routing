#ifndef SHIP_ROUTING_NODE_GENERATOR_H
#define SHIP_ROUTING_NODE_GENERATOR_H

#include <vector>
#include <list>

#include "data_processing.h"


struct Node;

struct PrepEdge {
    utils::Point source;
    utils::Point dest;
};

using Edges = std::vector<PrepEdge>;
using CoastlineEdges = std::vector<Edges>;

class ColumnGrid {
    using SegmentVector = std::vector<CoastlineEdges>;
public:
    ColumnGrid();

    void insert(const utils::Coastline& coastline);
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

    void setCoastlines(const utils::Coastlines& coastlines);
    std::vector<Node> run(int nodesNum);

private:
    [[nodiscard]] static bool rayIntersectsEdge(const utils::Point& point, const PrepEdge& edge);
    static bool pointLiesWithinCoastline(const utils::Point& point, const CoastlineEdges& coastlineEdges);
    static utils::Point getRandomPoint();

    ColumnGrid _grid;
};

#endif //SHIP_ROUTING_NODE_GENERATOR_H
