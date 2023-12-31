#include "preprocessing.h"

#include <osmium/io/pbf_input.hpp>
#include <osmium/osm/entity.hpp>
#include <osmium/osm/node_ref.hpp>
#include <osmium/visitor.hpp>
#include <osmium/index/map/sparse_mem_array.hpp>
#include <osmium/handler/node_locations_for_ways.hpp>

#include "nlohmann/json.hpp"

#include "easyloggingpp/easylogging++.h"

#include <fstream>


namespace preprocessing {

namespace {
    std::string kCoastlinesOSMPath = "coastlines/planet-coastlinespbf-cleaned.osm.pbf";
    std::string kCoastlinesPath = "coastlines/.coastlines";
    std::string kCoastlineGeoJsonPath = "coastlines/coastline.geojson";
}

size_t hash(const Point& point) {
    size_t seed = 0;
    hash_combine(seed, point.lon);
    hash_combine(seed, point.lat);
    return seed;
}

size_t hash(Coastline* coastline) {
    size_t seed = 0;
    hash_combine(seed, coastline);
    return seed;
}

void MyHandler::way(const osmium::Way& way) {
    Way wayCoords;

    for (const auto& node: way.nodes()) {
        wayCoords.push_back({node.lat(), node.lon()});
    }

    _ways.push_back(wayCoords);
}

MyHandler::Ways MyHandler::ways() const {
    return _ways;
}

MyHandler::Ways read_pbf(const std::string& coastlinesOSMPath) {
    LOG(INFO) << "Parsing pbf...";

    std::string path;
    if (coastlinesOSMPath.empty())
        path = kCoastlinesOSMPath;
    else
        path = coastlinesOSMPath;

    auto otypes = osmium::osm_entity_bits::node | osmium::osm_entity_bits::way;
    osmium::io::Reader reader{path, otypes};

    namespace map = osmium::index::map;
    using index_type = map::SparseMemArray<osmium::unsigned_object_id_type, osmium::Location>;
    using location_handler_type = osmium::handler::NodeLocationsForWays<index_type>;

    index_type index;
    location_handler_type location_handler{index};

    MyHandler handler;
    osmium::apply(reader, location_handler, handler);
    reader.close();

    LOG(INFO) << "PBF file at " << kCoastlinesOSMPath << " has been parsed.";
    return handler.ways();
}

Coastlines merge_ways(MyHandler::Ways& ways) {
    LOG(INFO) << "Merging ways...";
    using PointWayMap = std::unordered_map<size_t, MyHandler::Way*>;
    PointWayMap starts;
    PointWayMap ends;

    for (auto& way: ways) {
        starts[hash(way.front())] = &way;
        ends[hash(way.back())] = &way;
    }

    for (auto it = starts.begin(); it != starts.end();) {
        auto* way = it->second;
        auto start = way->front();
        auto end = way->back();
        if (start == end) {
            ++it;
            continue;
        }

        auto toMergeIt = ends.find(hash(start));
        if (toMergeIt != ends.end()) {
            auto* originalWay = toMergeIt->second;
            originalWay->insert(originalWay->end(), way->begin(), way->end());
            way->clear();

            it = starts.erase(it);
            ends.erase(ends.find(hash(end)));
            ends.erase(toMergeIt);
            ends[hash(end)] = originalWay;

            continue;
        }

        toMergeIt = starts.find(hash(end));
        if (toMergeIt != starts.end()) {
            auto* originalWay = toMergeIt->second;
            originalWay->insert(originalWay->begin(), way->begin(), way->end());
            way->clear();

            it = starts.erase(it);
            ends.erase(ends.find(hash(end)));
            starts.erase(toMergeIt);
            starts[hash(start)] = originalWay;

            continue;
        }
    }

    for (auto it = ways.begin(); it != ways.end();) {
        if (it->empty())
            it = ways.erase(it);
        else
            ++it;
    }

    for (auto& way: ways)
        for (auto it = way.begin(); it != std::prev(way.end());) {
            auto nextIt = std::next(it);
            if (*it == *nextIt)
                it = way.erase(it);
            else
                ++it;
        }

    LOG(INFO) << "Ways has been merged into coastlines.";
    return ways;
}

void save_coastline_to_geojson(const Coastlines& coastlines, int size) {
    using json = nlohmann::ordered_json;
    json j;
    j["type"] = "FeatureCollection";

    auto it = coastlines.begin();
    auto endIt = coastlines.end();
    for (; it != endIt; ++it) {
        if (it->size() < size)
            continue;
        json geometryObject, lineObject;
        lineObject["type"] = "LineString";

        auto coordsIt = it->begin();
        auto coordsEndIt = it->end();
        for (; coordsIt != coordsEndIt; ++coordsIt) {
            lineObject["coordinates"].push_back({coordsIt->lon, coordsIt->lat});
        }
        geometryObject["geometry"] = lineObject;
        geometryObject["properties"] = json::object();
        geometryObject["type"] = "Feature";
        j["features"].push_back(geometryObject);
        break;
    }

    std::ofstream stream(kCoastlineGeoJsonPath);
    stream << std::setw(1) << j;
    stream.close();

    LOG(INFO) << "Coastline has been saved to geojson file.";
}

void save_coastlines(const Coastlines& coastlines, const std::string& savePath) {
    LOG(INFO) << "Saving coastlines...";

    std::string path;
    if (savePath.empty())
        path = kCoastlinesPath;
    else
        path = savePath;

    std::ofstream stream(path);
    stream << std::setprecision(10);
    for (const auto& coastline: coastlines) {
        for (const auto& point: coastline)
            stream << point.lon << ";" << point.lat << ":";
        stream << std::endl;
    }
    stream.close();
    LOG(INFO) << "Coastlines has been saved to " << kCoastlinesPath << ".";
}

void load_coastlines(Coastlines& coastlines, const std::string& loadPath) {
    coastlines.clear();

    LOG(INFO) << "Loading coastlines...";

    std::string path;
    if (loadPath.empty())
        path = kCoastlinesPath;
    else
        path = loadPath;

    std::fstream stream(path, std::ios_base::in);
    std::string line;
    std::string pointStr;
    std::string numStr;
    while (std::getline(stream, line))
    {
        Coastline coastline;
        std::stringstream coastlineStream(line);
        while(std::getline(coastlineStream, pointStr, ':'))
        {
            std::stringstream pointStream(pointStr);

            std::getline(pointStream, numStr, ';');
            double lon = std::stod(numStr);

            std::getline(pointStream, numStr, ';');
            double lat = std::stod(numStr);

            coastline.push_back({lat, lon});
        }
        coastlines.push_back(coastline);
    }
    LOG(INFO) << "Coastlines has been loaded from " << kCoastlinesPath << ".";
}

} // preprocessing
