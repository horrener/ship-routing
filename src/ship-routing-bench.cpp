#include "input_parser.h"
#include "data_processing.h"
#include "log.h"
#include "graph.h"
#include "dijkstra.h"

#include <iostream>


namespace {
    const std::string kGraphPath = "graph/.graph";
}

void dijkstraBench(Graph* g1, int runsNum, long& avgTime) {
    Dijkstra dijkstra1(g1);

    std::size_t seed = static_cast<unsigned>(std::time(nullptr));
    std::srand(seed);

    long timeSum = 0;
    for (int i = 0; i < runsNum; ++i)
    {
        int sourceId;
        int destId;

        do {
            sourceId = static_cast<int>(std::rand()) % g1->nodesCount();
            destId = static_cast<int>(std::rand()) % g1->nodesCount();
        } while (sourceId == destId);

        long time;
        const auto path1 = dijkstra1.run(sourceId, destId, time, false);
        timeSum += time;
    }

    avgTime = timeSum / runsNum;
}


int main(int argc, char **argv) {
    setUpLogger();

    InputParser input(argc, argv);
    if (input.cmdOptionExists("-h") || input.cmdOptionExists("--help")){
        std::cout << "Usage: ./ship-routing-bench --graph-file file_path [options]\n\n";
        std::cout << "Options:\n";
        std::cout << "-h, --help        Displays this help.\n";
        std::cout << "-r, --runs        Number of runs. (Default: 200)\n";
        return 0;
    }
    const std::string &graphFilename = input.getCmdOption("--graph-file");
    if (graphFilename.empty()){
        std::cout << "No path provided to graph file.\n";
        return 1;
    }

    int runsNum = 200;
    if (input.cmdOptionExists("-r"))
        runsNum = std::stoi(input.getCmdOption("-r"));
    if (input.cmdOptionExists("--runs"))
        runsNum = std::stoi(input.getCmdOption("--runs"));
    if (runsNum < 1) {
        std::cout << "The provided number of runNum is less than 1.\n";
        return 1;
    }

    Graph g1;
    std::fstream fstream1(graphFilename, std::ios_base::in);
    g1.load(fstream1);

    long avgTime;
    dijkstraBench(&g1, runsNum, avgTime);
    using namespace std::chrono_literals;

    std::cout << "Average runs time: " << avgTime;

    return 0;
}