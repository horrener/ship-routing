#include "tools/input_parser.h"
#include "data_processing.h"
#include "tools/log.h"

#include <iostream>


int main(int argc, char **argv) {
    setUpLogger();

    InputParser input(argc, argv);
    if (input.cmdOptionExists("-h") || input.cmdOptionExists("--help")){
        std::cout << "Usage: ./ship-routing-merger --osm-file file_path [options]\n\n";
        std::cout << "Options:\n";
        std::cout << "-h, --help        Displays this help.\n";
        std::cout << "-o, --output      Output file. (Default location: /coastlines/.coastlines)\n";
        return 0;
    }
    const std::string &filename = input.getCmdOption("--osm-file");
    if (filename.empty()){
        std::cerr << "No path provided to osm file.\n";
        return 1;
    }

    std::string outputFilename;
    const std::string& outputFilenameCmd = input.getCmdOption("--output");
    if (outputFilename.empty())
        outputFilename = input.getCmdOption("-o");
    else
        outputFilename = outputFilenameCmd;

    auto ways = utils::read_pbf(filename);
    const auto coastlines = utils::merge_ways(ways);
    save_coastlines(coastlines, outputFilename);
    return 0;
}