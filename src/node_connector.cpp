#include "node_connector.h"
#include "graph.h"

#include <cmath>
#include <iostream>
#include <algorithm>

#include "easyloggingpp/easylogging++.h"


SimpleGrid::SimpleGrid() {
    _nLonSegments = std::ceil(360.0 / _kLonSegmentSize);
    _nLatSegments = std::ceil((_gridStartLat - _gridEndLat) / _kLatSegmentSize);
    _nodes.resize(_nLatSegments,
                  std::vector<std::vector<Node*>>(_nLonSegments, std::vector<Node*>()));
}

void SimpleGrid::insert(Node *node) {
    if (node->lat() > _gridStartLat)
    {
        _northCapNodes.push_back(node);
    }
    else if (node->lat() < _gridEndLat)
    {
        _southCapNodes.push_back(node);
    }
    else
    {
        int lonSegmentNum = getLonSegmentNum(node);
        int latSegmentNum = getLatSegmentNum(node);

        _nodes[latSegmentNum][lonSegmentNum].push_back(node);
    }
}

std::vector<Node *> SimpleGrid::getSurroundingNodes(Node *node) const {
    std::vector<Node*> surroundingNodes;

    if (node->lat() > _gridStartLat)
    {
        getSurroundingNodesInCap(surroundingNodes, node, Pole::North);
    }
    else if (node->lat() < _gridEndLat)
    {
        getSurroundingNodesInCap(surroundingNodes, node, Pole::South);
    }
    else
    {
        getSurroundingNodesInGrid(surroundingNodes, node);
    }

    surroundingNodes.erase(std::remove(surroundingNodes.begin(), surroundingNodes.end(), node),
                           surroundingNodes.end());

    return surroundingNodes;
}

int SimpleGrid::getLonSegmentNum(Node* node) const {
    int lonSegmentNum = std::floor((node->lon() - (-180)) / _kLonSegmentSize);
    if (lonSegmentNum == _nLonSegments)
        --lonSegmentNum;
    return lonSegmentNum;
}

int SimpleGrid::getLatSegmentNum(Node* node) const {
    int latSegmentNum = std::floor((_gridStartLat - node->lat()) / _kLatSegmentSize);
    if (latSegmentNum == _nLatSegments)
        --latSegmentNum;
    return latSegmentNum;
}

void SimpleGrid::getSurroundingNodesInCap(std::vector<Node *> &surroundingNodes,
                                          Node* node, SimpleGrid::Pole pole) const {
    int lonSegmentNum = getLonSegmentNum(node);

    if (pole == Pole::North)
        surroundingNodes.insert(surroundingNodes.end(), _northCapNodes.begin(), _northCapNodes.end());
    else
        surroundingNodes.insert(surroundingNodes.end(), _southCapNodes.begin(), _southCapNodes.end());

    int lonRadius = 8;
    int latRadius = 1;

    for (int i = 1; i <= latRadius; ++i)
    {
        int latIndex;
        if (pole == Pole::North)
            latIndex = i - 1;
        else
            latIndex = _nodes.size() - i;

        surroundingNodes.insert(surroundingNodes.end(),
                                _nodes[latIndex][lonSegmentNum].begin(),
                                _nodes[latIndex][lonSegmentNum].end());

        for (int j = 1; j <= lonRadius; ++j)
        {
            int eastIndex = (lonSegmentNum + j) % _nLonSegments;
            int westIndex = lonSegmentNum - j;
            if (westIndex < 0)
                westIndex += _nLonSegments;

            const auto eastCell = _nodes[latIndex][eastIndex];
            const auto westCell = _nodes[latIndex][westIndex];
            surroundingNodes.insert(surroundingNodes.end(), eastCell.begin(), eastCell.end());
            surroundingNodes.insert(surroundingNodes.end(), westCell.begin(), westCell.end());
        }
    }
}

void SimpleGrid::getSurroundingNodesInGrid(std::vector<Node *> &surroundingNodes, Node* node) const {
    int lonSegmentNum = getLonSegmentNum(node);
    int latSegmentNum = getLatSegmentNum(node);

    int lonRadius;
    int latRadius = 1;
    double lat = std::abs(node->lat());
    if (lat < 45)
        lonRadius = 1;
    else if (lat < 65)
        lonRadius = 2;
    else if (lat < 75)
        lonRadius = 3;
    else if (lat < 80)
        lonRadius = 4;
    else
        lonRadius = 8;

    for (int i = 0; i <= latRadius; ++i)
    {
        int northLatIndex = latSegmentNum - i;
        if (northLatIndex < 0 || northLatIndex == latSegmentNum)
        {
            northLatIndex = -1;
            if (i == latRadius)
                surroundingNodes.insert(surroundingNodes.end(),
                                        _northCapNodes.begin(), _northCapNodes.end());
        }

        int southLatIndex = latSegmentNum + i;
        if (southLatIndex > _nodes.size() - 1)
        {
            southLatIndex = -1;
            if (i == latRadius)
                surroundingNodes.insert(surroundingNodes.end(),
                                        _southCapNodes.begin(), _southCapNodes.end());
        }

        if (northLatIndex != -1)
            surroundingNodes.insert(surroundingNodes.end(),
                                    _nodes[northLatIndex][lonSegmentNum].begin(),
                                    _nodes[northLatIndex][lonSegmentNum].end());

        if (southLatIndex != -1)
            surroundingNodes.insert(surroundingNodes.end(),
                                    _nodes[southLatIndex][lonSegmentNum].begin(),
                                    _nodes[southLatIndex][lonSegmentNum].end());

        for (int j = 1; j <= lonRadius; ++j)
        {
            int eastIndex = (lonSegmentNum + j) % _nLonSegments;
            int westIndex = lonSegmentNum - j;
            if (westIndex < 0)
                westIndex += _nLonSegments;

            if (northLatIndex != -1)
            {
                const auto eastCell = _nodes[northLatIndex][eastIndex];
                const auto westCell = _nodes[northLatIndex][westIndex];
                surroundingNodes.insert(surroundingNodes.end(), eastCell.begin(), eastCell.end());
                surroundingNodes.insert(surroundingNodes.end(), westCell.begin(), westCell.end());
            }

            if (southLatIndex != -1)
            {
                const auto eastCell = _nodes[southLatIndex][eastIndex];
                const auto westCell = _nodes[southLatIndex][westIndex];
                surroundingNodes.insert(surroundingNodes.end(), eastCell.begin(), eastCell.end());
                surroundingNodes.insert(surroundingNodes.end(), westCell.begin(), westCell.end());
            }
        }
    }
}

NodeConnector::NodeConnector(Graph *g) : _g(g) { }

void NodeConnector::run() {
    LOG(INFO) << "Node connection has started.";

    SimpleGrid grid;

    LOG(INFO) << "Preprocessing...";
    const auto nodes = _g->nodes();
    for (auto* node: nodes)
        grid.insert(node);

    auto addDest = [](Node* source, Node* dest, double distance) {
        source->addDestination(dest, distance);
        dest->addDestination(source, distance);
    };

    int r = 6371; // km
    int nProcessed = 0;
    for (auto* node: nodes)
    {
        ++nProcessed;
        if (nProcessed % 500000 == 0)
            LOG(INFO) << "Connected " << nProcessed << " nodes.";

        double southWestMinDist = INFINITY;
        double southEastMinDist = INFINITY;
        double northWestMinDist = INFINITY;
        double northEastMinDist = INFINITY;

        Node* southWest = nullptr;
        Node* southEast = nullptr;
        Node* northWest = nullptr;
        Node* northEast = nullptr;

        double latitude1 = node->lat() * M_PI / 180.0;
        double longitude1 = node->lon() * M_PI / 180.0;

        const auto surroundingNodes = grid.getSurroundingNodes(node);
        for (auto* candidateNeighbourNode: surroundingNodes)
        {
            double latitude2 = candidateNeighbourNode->lat() * M_PI / 180.0;
            double longitude2 = candidateNeighbourNode->lon() * M_PI / 180.0;
            double lonDifference = std::abs(longitude1 - longitude2);

            double d = 2 * r * std::asin(std::sqrt(
                    std::pow(std::sin((latitude2 - latitude1) / 2), 2) +
                    std::cos(latitude1) * std::cos(latitude2) * std::pow(std::sin((longitude2 - longitude1) / 2), 2)
            ));

            if (d > 30)
                continue;

            if (((longitude2 < longitude1 && lonDifference < 2) || (lonDifference > 5.5 && longitude1 < -2.8 && longitude2 > longitude1))
                && latitude2 < latitude1 && d < southWestMinDist) {
                southWestMinDist = d;
                southWest = candidateNeighbourNode;
            }

            if (((longitude2 < longitude1 && lonDifference < 2) || (lonDifference > 5.5 && longitude1 < -2.8 && longitude2 > longitude1))
                && latitude2 > latitude1 && d < northWestMinDist) {
                northWestMinDist = d;
                northWest = candidateNeighbourNode;
            }

            if (((longitude2 > longitude1 && lonDifference < 2) || (lonDifference > 5.5 && longitude1 > 2.8 && longitude2 < longitude1))
                && latitude2 > latitude1 && d < northEastMinDist) {
                northEastMinDist = d;
                northEast = candidateNeighbourNode;
            }

            if (((longitude2 > longitude1 && lonDifference < 2) || (lonDifference > 5.5 && longitude1 > 2.8 && longitude2 < longitude1))
                && latitude2 < latitude1 && d < southEastMinDist) {
                southEastMinDist = d;
                southEast = candidateNeighbourNode;
            }
        }

        if (southWest != nullptr)
            addDest(node, southWest, southWestMinDist);
        if (southEast != nullptr)
            addDest(node, southEast, southEastMinDist);
        if (northWest != nullptr)
            addDest(node, northWest, northWestMinDist);
        if (northEast != nullptr)
            addDest(node, northEast, northEastMinDist);
    }

    LOG(INFO) << "Node connection has finished.";
}
