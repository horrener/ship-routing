#ifndef SHIP_ROUTING_PREPROCESSING_H
#define SHIP_ROUTING_PREPROCESSING_H

#include <iomanip>
#include <list>

#include <osmium/osm/way.hpp>
#include <osmium/handler.hpp>


namespace preprocessing {

struct Point {
    double lat;
    double lon;

    friend bool operator==(const Point& lhs, const Point& rhs) {
        return lhs.lon == rhs.lon && lhs.lat == rhs.lat;
    }
};

using Coastline = std::list<Point>;
using Coastlines = std::list<Coastline>;


template<class T>
void hash_combine(size_t &seed, const T &v) {
    std::hash<T> hasher;
    seed ^= hasher(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
}

size_t hash(const std::pair<double, double>& pair);
size_t hash(Coastline* coastline);

class MyHandler : public osmium::handler::Handler {
public:
    using Way = std::list<Point>;
    using Ways = std::list<Way>;

    void way(const osmium::Way& way);
    [[nodiscard]] Ways ways() const;

private:
    Ways _ways;
};

MyHandler::Ways read_pbf(const std::string& coastlinesOSMPath = std::string());
Coastlines merge_ways(MyHandler::Ways& ways);
void save_coastline_to_json(const Coastlines& coastlines, int size);
void save_coastlines(const Coastlines& coastlines, const std::string& savePath = std::string());
void load_coastlines(Coastlines& coastlines, const std::string& loadPath = std::string());

} // preprocessing

#endif //SHIP_ROUTING_PREPROCESSING_H
