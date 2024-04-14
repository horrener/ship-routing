#include "tools/log.h"
#include "ch_graph.h"
#include "bi_dijkstra.h"
#include "tools/input_parser.h"


namespace {
    const std::string kCHGraphPath = "../graph/.ch_graph";
}


void dijkstraBench(ch::CHGraph* g, int runsNum, long& avgTime, int& avgPopped, bool doStall = true) {
    ch::BiDijkstra biDijkstra(g);

    std::size_t seed = static_cast<unsigned>(std::time(nullptr));
    std::srand(seed);

    long poppedSum = 0;
    long timeSum = 0;
    for (int i = 0; i < runsNum; ++i)
    {
        int sourceId;
        int destId;

        do {
            sourceId = static_cast<int>(std::rand()) % g->nodesCount();
            destId = static_cast<int>(std::rand()) % g->nodesCount();
        } while (sourceId == destId);

        const auto result = biDijkstra.run(sourceId, destId, doStall, false);
        timeSum += result.getTime();
        poppedSum += result.getPoppedCount();
    }

    avgTime = timeSum / runsNum;
    avgPopped = poppedSum / runsNum;
}


int main(int argc, char **argv) {
    setUpLogger();

    int runsNum = 1000;
    InputParser input(argc, argv);
    if (input.cmdOptionExists("-h") || input.cmdOptionExists("--help")){
        std::cout << "Usage: ./sr-ch-bench --ch-graph-file file_path [options]\n\n";
        std::cout << "Options:\n";
        std::cout << "-h, --help        Displays this help.\n";
        std::cout << "-r, --runs        Number of runs. (Default: " << runsNum << ")\n";
        return 0;
    }
    const std::string &graphFilename = input.getCmdOption("--ch-graph-file");
    if (graphFilename.empty()){
        std::cerr << "No path provided to ch graph file.\n";
        return 1;
    }

    if (input.cmdOptionExists("-r"))
        runsNum = std::stoi(input.getCmdOption("-r"));
    if (input.cmdOptionExists("--runs"))
        runsNum = std::stoi(input.getCmdOption("--runs"));
    if (runsNum < 1) {
        std::cerr << "The provided number of runNum is less than 1.\n";
        return 1;
    }

    ch::CHGraph g;
    std::fstream fstream(graphFilename, std::ios_base::in);
    g.load(fstream);

    int avgPopped;
    long avgTime;
    dijkstraBench(&g, runsNum, avgTime, avgPopped);
    LOG(INFO) << "Number of runs: " << runsNum << ". Average run time (ms): " << avgTime << " Average popped: " << avgPopped;

    dijkstraBench(&g, runsNum, avgTime, avgPopped, false);
    LOG(INFO) << "(No stall-on-demand) Number of runs: " << runsNum << ". Average run time (ms): " << avgTime << " Average popped: " << avgPopped;

    return 0;
}
