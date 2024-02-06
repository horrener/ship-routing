#include "node_generator.h"
#include "graph.h"

#include <cmath>
#include <ctime>
#include <cstdlib>

#include "easyloggingpp/easylogging++.h"


namespace {
    const double kLonSegmentSize = 0.001;
    const double kRadius = 6371000;
}

using namespace preprocessing;

ColumnGrid::ColumnGrid() {
    _nLonSegments = std::ceil(360.0 / kLonSegmentSize);
    _mapLonSegments.resize(_nLonSegments, CoastlineEdges());
}

void ColumnGrid::insert(const Coastline &coastline) {
    std::vector<bool> isCoastlineAddedToSegment(_nLonSegments, false);

    for (auto it = coastline.begin(); it != std::prev(coastline.end()); ++it) {
        auto nextIt = std::next(it);

        int startPointSegmentNum = getLonSegmentNum(it->lon);
        int endPointSegmentNum = getLonSegmentNum(nextIt->lon);

        Point source{*it}, dest{*nextIt};
        PrepEdge edge{source, dest};

        if (startPointSegmentNum != endPointSegmentNum)
        {
            if (std::abs(endPointSegmentNum - startPointSegmentNum) > 1)
                for (int j = std::min(startPointSegmentNum, endPointSegmentNum) + 1;
                     j < std::max(startPointSegmentNum, endPointSegmentNum); ++j)
                    addEdgeToMap(j, edge, isCoastlineAddedToSegment);

            addEdgeToMap(startPointSegmentNum, edge, isCoastlineAddedToSegment);
            addEdgeToMap(endPointSegmentNum, edge, isCoastlineAddedToSegment);
        }
        else
            addEdgeToMap(startPointSegmentNum, edge, isCoastlineAddedToSegment);
    }
}

void ColumnGrid::addEdgeToMap(int segmentIndex, const PrepEdge &edge, std::vector<bool> &isCoastlineAddedToSegment) {
    if (!isCoastlineAddedToSegment[segmentIndex])
    {
        isCoastlineAddedToSegment[segmentIndex] = true;
        _mapLonSegments[segmentIndex].push_back({edge});
    }
    else
        _mapLonSegments[segmentIndex].back().push_back(edge);
}

int ColumnGrid::getLonSegmentNum(double lon) const {
    int segmentNum = std::ceil((lon - (-180)) / kLonSegmentSize);
    if (segmentNum == _nLonSegments)
        --segmentNum;
    return segmentNum;
}

CoastlineEdges ColumnGrid::getCoastlineEdges(double lon) const {
    return _mapLonSegments[getLonSegmentNum(lon)];
}

void NodeGenerator::setCoastlines(const Coastlines &coastlines) {
    for (const auto& coastline: coastlines)
        _grid.insert(coastline);
}

std::vector<Node> NodeGenerator::run(int nodesNum) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    LOG(INFO) << "Node generation has started.";

    std::vector<Node> nodes;
    int nGenerated = 0;
    while (nGenerated < nodesNum)
    {
        Point point = getRandomPoint();

        if (!pointLiesWithinCoastline(point, _grid.getCoastlineEdges(point.lon))) {
            ++nGenerated;
            if (nGenerated % 1000000 == 0)
                LOG(INFO) << "Generated " << nGenerated << " nodes.";
            nodes.push_back({static_cast<NodeId>(nodes.size()), point.lon, point.lat});
        }
    }

    LOG(INFO) << "Node generation has finished.";
    return nodes;
}

Point NodeGenerator::getRandomPoint() {
    double z = -kRadius + 2.0 * kRadius * (static_cast<double>(std::rand()) / RAND_MAX);
    double phi = 2.0 * M_PI * (static_cast<double>(std::rand()) / RAND_MAX);

    double x = std::sqrt(kRadius * kRadius - z * z) * std::cos(phi);
    double y = std::sqrt(kRadius * kRadius - z * z) * std::sin(phi);

    double longitude = std::atan2(y, x);

    double radius_xy = std::sqrt(x * x + y * y);
    double latitude = std::atan2(z, radius_xy);

    longitude = longitude * 180.0 / M_PI;
    latitude = latitude * 180.0 / M_PI;

    return {latitude, longitude};
}

bool NodeGenerator::rayIntersectsEdge(const Point &p, const PrepEdge &edge) {
    if (edge.dest.lon == p.lon && edge.source.lon == p.lon)
        return false;

    if (edge.dest.lon == p.lon)
        return false;

    long double lat = p.lat * 180.0 / M_PI;
    long double lon = p.lon * 180.0 / M_PI;
    long double lat1 = edge.source.lat * 180.0 / M_PI;
    long double lon1 = edge.source.lon * 180.0 / M_PI;
    long double lat2 = edge.dest.lat * 180.0 / M_PI;
    long double lon2 = edge.dest.lon * 180.0 / M_PI;

    if (lon1 > lon2) {
        std::swap(lon1, lon2);
        std::swap(lat1, lat2);
    }

    if (lon1 <= lon && lon <= lon2) {
        if (lon1 != lon2) {
            long double alpha = (lon - lon1) / (lon2 - lon1);
            long double latIntersection = alpha * lat2 + (1 - alpha) * lat1;
            return lat < latIntersection;
        } else
            return lat >= lat1;
    }

    return false;
}

bool
NodeGenerator::pointLiesWithinCoastline(const Point &point, const CoastlineEdges &coastlineEdges) {
    int numEdgesIntersected = 0;
    for (const auto& edges: coastlineEdges)
    {
        for (auto it = edges.begin(); it != edges.end(); ++it)
        {
            if (it->source.lon == it->dest.lon && it->dest.lon == point.lon)
                continue;
            if (it->source.lon == point.lon)
                continue;

            if (it->dest.lon == point.lon)
            {
                auto nextIt = it;
                do {
                    nextIt = std::next(nextIt);
                    if (nextIt == edges.end())
                        nextIt = edges.begin();
                } while (nextIt->source.lon == nextIt->dest.lon && nextIt->dest.lon == it->dest.lon);

                if (it->dest.lon == point.lon && nextIt->source.lon == point.lon)
                {
                    if (point.lon == 180 || point.lon == -180)
                    {
                        if (point.lat > std::min(nextIt->source.lat, it->dest.lat)
                            && point.lat < std::max(nextIt->source.lat, it->dest.lat))
                            ++numEdgesIntersected;
                    }
                    else if (it->source.lon < point.lon && nextIt->dest.lon > point.lon
                             || it->source.lon > point.lon && nextIt->dest.lon < point.lon)
                    {
                        if (point.lat < std::min(nextIt->source.lat, it->dest.lat))
                            ++numEdgesIntersected;
                    }

                    if (std::distance(it, nextIt) < 0)
                        break;
                    it = nextIt;
                    continue;
                }
            }

            if (rayIntersectsEdge(point, *it))
                ++numEdgesIntersected;
        }
    }

    return numEdgesIntersected % 2 != 0;
}