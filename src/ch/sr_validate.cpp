#include "tools/log.h"
#include "orig/graph.h"
#include "ch_graph.h"
#include "orig/dijkstra.h"
#include "bi_dijkstra.h"
#include "tools/input_parser.h"
#include "query_result.h"

#include <thread>
#include <mutex>

std::mutex m;

namespace {
    const std::string kCHGraphPath = "../graph/.ch_graph";
    const std::string kGraphPath = "../graph/.graph";
    const int kRunsNum = 100;
}


bool validate(Dijkstra* dijkstra, ch::BiDijkstra* biDijkstra, NodeId source, NodeId target) {
    const auto origResult = dijkstra->run(source, target, false);
    const auto chResult = biDijkstra->run(source, target, true, false);

    if (origResult.getDist() != chResult.getDist())
    {
        LOG(ERROR) << "The distances do not match for source " << source << " and target " << target;
        LOG(ERROR) << "CH distance: " << chResult.getDist() << " original distance: " << origResult.getDist();
        return false;
    }
    return true;
}

void validateChunk(ch::CHGraph* chGraph, Graph* origGraph,
                   const std::vector<NodeId>& sources, const std::vector<NodeId>& targets,
                   int beginIndex, int endIndex, int& failedCount, int& processedCount) {
    Dijkstra dijkstra(origGraph);
    ch::BiDijkstra biDijkstra(chGraph);

    for (int i = beginIndex; i < endIndex; ++i)
    {
        bool ok = validate(&dijkstra, &biDijkstra, sources[i], targets[i]);

        const std::lock_guard<std::mutex> lock(m);
        failedCount += !ok;
        ++processedCount;
    }
}

int main(int argc, char **argv) {
    setUpLogger();

    int runsNum = kRunsNum;
    InputParser input(argc, argv);
    if (input.cmdOptionExists("-h") || input.cmdOptionExists("--help")) {
        std::cout << "Usage: ./sr-validate --graph-file file_path --ch-graph-file file_path [options]\n\n";
        std::cout << "Options:\n";
        std::cout << "-h, --help        Displays this help.\n";
        std::cout << "-j, --jobs        Number of jobs.\n";
        std::cout << "-r, --runs        Number of runs. (Default: " << runsNum << ")\n";
        return 0;
    }

    const std::string &graphFilename = input.getCmdOption("--graph-file");
    if (graphFilename.empty()){
        std::cerr << "No path provided to graph file.\n";
        return 1;
    }
    const std::string &chGraphFilename = input.getCmdOption("--ch-graph-file");
    if (chGraphFilename.empty()){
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

    int threadsNum = 1;
    if (input.cmdOptionExists("-j"))
        threadsNum = std::stoi(input.getCmdOption("-j"));
    if (input.cmdOptionExists("--jobs"))
        threadsNum = std::stoi(input.getCmdOption("--jobs"));
    if (threadsNum < 1) {
        std::cerr << "The provided number of jobs is less than 1.\n";
        return 1;
    }

    ch::CHGraph chGraph;
    std::fstream chFstream(chGraphFilename, std::ios_base::in);
    chGraph.load(chFstream);

    Graph originalGraph;
    std::fstream fstream(graphFilename, std::ios_base::in);
    originalGraph.load(fstream);

    if (chGraph.nodesCount() != originalGraph.nodesCount())
    {
        LOG(ERROR) << "CH graph nodes count differs from original graph nodes count.";
        return 1;
    }

    std::size_t seed = static_cast<unsigned>(std::time(nullptr));
    std::srand(seed);

    std::vector<NodeId> sources;
    std::vector<NodeId> targets;
    for (int i = 0; i < runsNum; ++i)
    {
        NodeId source;
        NodeId target;

        do {
            source = static_cast<NodeId>(std::rand()) % originalGraph.nodesCount();
            target = static_cast<NodeId>(std::rand()) % originalGraph.nodesCount();
        } while (source == target);

        sources.push_back(source);
        targets.push_back(target);
    }

    int failedCount = 0;
    int processedCount = 0;
    std::vector<std::thread> threads(threadsNum);
    int beginIndex, endIndex;
    int chunkSize = sources.size() / threads.size();
    for (std::size_t i = 0; i < threads.size(); ++i)
    {
        beginIndex = i * chunkSize;
        endIndex = beginIndex + chunkSize;
        if (i == threads.size() - 1)
            endIndex += sources.size() % threads.size();

        threads[i] = std::thread(&validateChunk, &chGraph, &originalGraph,
                                 std::ref(sources), std::ref(targets),
                                 beginIndex, endIndex, std::ref(failedCount), std::ref(processedCount));
    }

    using namespace std::chrono_literals;
    int prevProcessCount = 0;
    int interval = 100;
    while (processedCount != runsNum)
    {
        std::this_thread::sleep_for(100ms);
        const std::lock_guard<std::mutex> lock(m);
        if (processedCount % interval == 0 && prevProcessCount != processedCount
            || processedCount / interval > prevProcessCount / interval )
            LOG(INFO) << "Current runs: " << processedCount << " Failed: " << failedCount;
        prevProcessCount = processedCount;
    }

    for (auto& thr: threads)
        thr.join();

    LOG(INFO) << "Final result: " << failedCount << " failed.";

    return 0;
}

