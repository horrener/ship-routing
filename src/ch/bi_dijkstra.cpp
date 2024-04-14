#include "bi_dijkstra.h"
#include "easyloggingpp/easylogging++.h"

#include <chrono>


namespace ch {

BiDijkstra::BiDijkstra(CHGraph *g) : _g(g) {
    _distFwd.resize(_g->nodesCount());
    _distBwd.resize(_g->nodesCount());
    _prevFwd.resize(_g->nodesCount());
    _prevBwd.resize(_g->nodesCount());
    _visitedNodesBwd.resize(_g->nodesCount());
    _visitedNodesFwd.resize(_g->nodesCount());
}

void BiDijkstra::reset() {
    std::fill(_distFwd.begin(), _distFwd.end(), INVALID_DIST);
    std::fill(_distBwd.begin(), _distBwd.end(), INVALID_DIST);
    std::fill(_prevFwd.begin(), _prevFwd.end(), INVALID_EDGE);
    std::fill(_prevBwd.begin(), _prevBwd.end(), INVALID_EDGE);
    std::fill(_visitedNodesBwd.begin(), _visitedNodesBwd.end(), false);
    std::fill(_visitedNodesFwd.begin(), _visitedNodesFwd.end(), false);

    clearPQ(_heapFwd);
    clearPQ(_heapBwd);
}

QueryResult BiDijkstra::run(NodeId source, NodeId dest, bool doStall, bool doLogging) {
    reset();

    if (doLogging)
        LOG(INFO) << "Starting dijkstra run between nodes " << source << " and " << dest;

    auto begin = std::chrono::steady_clock::now();

    const auto& edges = _g->edges();
    const auto& inEdges = _g->inEdges();
    const auto& outEdges = _g->outEdges();

    Distance bestDist = INVALID_DIST;
    NodeId meetingNode = INVALID_NODE;
    int poppedCount = 0;

    _heapFwd.push({0, source, static_cast<EdgeId>(INVALID_EDGE)});
    _heapBwd.push({0, dest, static_cast<EdgeId>(INVALID_EDGE)});

    while (!_heapFwd.empty() || !_heapBwd.empty())
    {
        while (!_heapFwd.empty()) {
            const auto element = _heapFwd.top();
            _heapFwd.pop();
            ++poppedCount;

            if (element.distance > bestDist)
                break;
            if (element.distance >= _distFwd[element.node])
                continue;

            _distFwd[element.node] = element.distance;
            _prevFwd[element.node] = element.prev;

            if (doStall)
            {
                bool stall = false;
                EdgeId bwdBeginIndex = _g->inGoingEdgesBeginIndex(element.node);
                EdgeId bwdEndIndex = _g->inGoingEdgesEndIndex(element.node);
                for (EdgeId i = bwdBeginIndex; i < bwdEndIndex; ++i) {
                    if (_distFwd[inEdges[i]->from] != INVALID_DIST &&
                        _distFwd[inEdges[i]->from] + inEdges[i]->dist < element.distance) {
                        stall = true;
                        break;
                    }
                }

                if (stall)
                    continue;
            }

            EdgeId beginIndex = _g->outGoingEdgesBeginIndex(element.node);
            EdgeId endIndex = _g->outGoingEdgesEndIndex(element.node);

            for (EdgeId i = beginIndex; i < endIndex; ++i)
            {
                Distance alt = element.distance + outEdges[i]->dist;
                if (alt < _distFwd[outEdges[i]->to])
                {
                    _heapFwd.push({alt, outEdges[i]->to, outEdges[i]->id});
                }
            }

            _visitedNodesFwd[element.node] = true;
            if (_distBwd[element.node] != INVALID_DIST
                && element.distance + _distBwd[element.node] < bestDist)
            {
                bestDist = element.distance + _distBwd[element.node];
                meetingNode = element.node;
            }

            break;
        }

        while (!_heapBwd.empty())
        {
            const auto element = _heapBwd.top();
            _heapBwd.pop();
            ++poppedCount;

            if (element.distance > bestDist)
                break;
            if (element.distance >= _distBwd[element.node])
                continue;

            _distBwd[element.node] = element.distance;
            _prevBwd[element.node] = element.prev;

            if (doStall)
            {
                bool stall = false;
                EdgeId fwdBeginIndex = _g->outGoingEdgesBeginIndex(element.node);
                EdgeId fwdEndIndex = _g->outGoingEdgesEndIndex(element.node);
                for (EdgeId i = fwdBeginIndex; i < fwdEndIndex; ++i) {
                    if (_distBwd[outEdges[i]->to] != INVALID_DIST &&
                        _distBwd[outEdges[i]->to] + outEdges[i]->dist < element.distance) {
                        stall = true;
                        break;
                    }
                }

                if (stall)
                    continue;
            }

            EdgeId beginIndex = _g->inGoingEdgesBeginIndex(element.node);
            EdgeId endIndex = _g->inGoingEdgesEndIndex(element.node);

            for (EdgeId i = beginIndex; i < endIndex; ++i)
            {
                Distance alt = element.distance + inEdges[i]->dist;
                if (alt < _distBwd[inEdges[i]->from])
                {
                    _heapBwd.push({alt, inEdges[i]->from, inEdges[i]->id});
                }
            }

            _visitedNodesBwd[element.node] = true;
            if (_distFwd[element.node] != INVALID_DIST
                && element.distance + _distFwd[element.node] < bestDist)
            {
                bestDist = element.distance + _distFwd[element.node];
                meetingNode = element.node;
            }

            break;
        }
    }

    auto end = std::chrono::steady_clock::now();
    long time = std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count();

    if (meetingNode == INVALID_NODE)
        return {{}, poppedCount, bestDist, time};

    std::vector<EdgeId> pathFwd;
    EdgeId current = _prevFwd[meetingNode];
    while (current != INVALID_EDGE)
    {
        pathFwd.push_back(current);
        current = _prevFwd[edges[current].from];
    }
    std::reverse(pathFwd.begin(), pathFwd.end());

    std::vector<EdgeId> pathBwd;
    current = _prevBwd[meetingNode];
    while (current != INVALID_EDGE)
    {
        pathBwd.push_back(current);
        current = _prevBwd[edges[current].to];
    }
    std::vector<EdgeId> shortcutsPath = pathFwd;
    shortcutsPath.insert(shortcutsPath.end(), pathBwd.begin(), pathBwd.end());

    const auto path = _g->unpack(shortcutsPath);

    if (doLogging)
        LOG(INFO) << "Dijkstra run has finished. Resulting path contains " << path.size() << " edges. Running time(ms): " << time;

    return {path, poppedCount, bestDist, time};
}

template<class T, class S, class C>
void BiDijkstra::clearPQ(std::priority_queue<T, S, C> &q) {
    q = std::priority_queue<T, S, C>();
}

} // ch