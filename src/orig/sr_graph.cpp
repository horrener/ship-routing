#include "tools/input_parser.h"
#include "preprocessing/data_processing.h"
#include "tools/log.h"
#include "graph.h"
#include "preprocessing/node_generator.h"
#include "preprocessing/node_connector.h"

#include <iostream>


namespace {
    const std::string kGraphPath = "graph/.graph";
}


int main(int argc, char **argv) {
    setUpLogger();

    InputParser input(argc, argv);
    if (input.cmdOptionExists("-h") || input.cmdOptionExists("--help")){
        std::cout << "Usage: ./ship-routing-graph --coastlines-file file_path [options]\n\n";
        std::cout << "Options:\n";
        std::cout << "-h, --help        Displays this help.\n";
        std::cout << "-n, --nodes       Number of nodes. (Default: 100.000)\n";
        std::cout << "-o, --output      Output file. (Default location: graph/.graph)\n";
        return 0;
    }
    const std::string &coastlinesFilename = input.getCmdOption("--coastlines-file");
    if (coastlinesFilename.empty()){
        std::cerr << "No path provided to coastlines file.\n";
        return 1;
    }

    std::string outputFilename;
    const std::string& outputFilenameCmd = input.getCmdOption("--output");
    if (outputFilename.empty())
        outputFilename = input.getCmdOption("-o");
    else
        outputFilename = outputFilenameCmd;

    int nodesNum = 100000;
    if (input.cmdOptionExists("-n"))
        nodesNum = std::stoi(input.getCmdOption("-n"));
    if (input.cmdOptionExists("--nodes"))
        nodesNum = std::stoi(input.getCmdOption("--nodes"));
    if (nodesNum < 0) {
        std::cerr << "The provided number of nodes is negative.\n";
        return 1;
    }

    utils::Coastlines coastlines;
    utils::load_coastlines(coastlines, coastlinesFilename);

    NodeGenerator generator;
    generator.setCoastlines(coastlines);
    const auto nodes = generator.run(nodesNum);

    NodeConnector connector;
    const auto edges = connector.run(nodes);
    Graph g(nodes, edges);

    LOG(INFO) << "Graph generated";
    LOG(INFO) << "Number of nodes: " << g.nodesCount();
    LOG(INFO) << "Number of edges: " << g.edgesCount();

    if (outputFilename.empty())
        outputFilename = kGraphPath;
    std::ofstream ofstream(outputFilename);
    g.save(ofstream);

    return 0;
}