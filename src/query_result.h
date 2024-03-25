#ifndef SHIP_ROUTING_QUERY_RESULT_H
#define SHIP_ROUTING_QUERY_RESULT_H

#include <vector>
#include "aliases.h"


class QueryResult {
public:
    QueryResult(const std::vector<EdgeId>& path, int poppedCount, Distance dist, long time)
            : _path(path), _poppedCount(poppedCount), _dist(dist), _time(time) {}
    QueryResult() = default;

    [[nodiscard]] bool pathExists() const { return !_path.empty(); }
    [[nodiscard]] std::vector<EdgeId> getPath() const { return _path; };
    [[nodiscard]] int getPoppedCount() const { return _poppedCount; }
    [[nodiscard]] Distance getDist() const { return _dist; }
    [[nodiscard]] long getTime() const { return _time; }

private:
    std::vector<EdgeId> _path;
    int _poppedCount{};
    Distance _dist{};
    long _time{};
};

#endif //SHIP_ROUTING_QUERY_RESULT_H
