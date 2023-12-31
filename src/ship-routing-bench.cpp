#include "input_parser.h"
#include "preprocessing.h"
#include "log.h"
#include "graph.h"
#include "dijkstra.h"

#include <iostream>
#include <thread>
#include <mutex>


std::mutex m;

namespace {
    const std::string kGraphPath = "graph/.graph";
}

//TODO: more threadsNum probably results in greater average time; investigate
//TODO: maybe, cpu frequency drops as more threads involved (fast tests showed that its not an issue)
//TODO: until fix, set -j 1 to keep the results consistent

void dijkstraBench(Graph* g, int runsNum, long& avgTime, int& nCurrentOverallRuns) {
    Dijkstra dijkstra(g);

    auto threadId = std::hash<std::thread::id>{}(std::this_thread::get_id());
    std::size_t seed = static_cast<unsigned>(std::time(nullptr)) ^ threadId;
    std::srand(seed);

    long timeSum = 0;
    for (int i = 0; i < runsNum; ++i)
    {
        int sourceId;
        int destId;

        do {
            sourceId = static_cast<int>(std::rand()) % g->nodesCount();
            destId = static_cast<int>(std::rand()) % g->nodesCount();
        } while (sourceId == destId);

        long time;
        const auto path = dijkstra.run(sourceId, destId, time, false);
        timeSum += time;

        std::lock_guard<std::mutex> guard(m);
        ++nCurrentOverallRuns;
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
        std::cout << "-j                Number of threads.\n";
        return 0;
    }
    const std::string &graphFilename = input.getCmdOption("--graph-file");
    if (graphFilename.empty()){
        std::cout << "No path provided to graph file.\n";
        return 1;
    }

    int threadsNum = 1;
    if (input.cmdOptionExists("-j"))
        threadsNum = std::stoi(input.getCmdOption("-j"));
    if (threadsNum < 1) {
        std::cout << "The provided number of threads is less than 1.\n";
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

    Graph g;
    std::fstream fstream(graphFilename, std::ios_base::in);
    g.load(fstream);

    int nCurrentOverallRuns = 0;
    std::vector<std::thread> threads(threadsNum);
    std::vector<long> sumsAcrossThreads(threadsNum, 0);
    for (std::size_t i = 0; i < threadsNum; ++i)
    {
        int threadRuns = runsNum / threadsNum;
        if (i == threadsNum - 1)
            threadRuns += runsNum % threadsNum;
        threads[i] = std::thread(dijkstraBench, &g, threadRuns,
                                 std::ref(sumsAcrossThreads[i]), std::ref(nCurrentOverallRuns));
    }

    using namespace std::chrono_literals;

    int prevLogNum = 0;
    while (true)
    {
        std::this_thread::sleep_for(50ms);
        std::lock_guard<std::mutex> guard(m);
        if (nCurrentOverallRuns == runsNum)
        {
            LOG(INFO) << "Current dijkstra runs " << nCurrentOverallRuns;
            break;
        }
        if (nCurrentOverallRuns / 50 != prevLogNum / 50)
        {
            LOG(INFO) << "Current dijkstra runs " << nCurrentOverallRuns;
            prevLogNum = nCurrentOverallRuns;
        }
    }

    for (auto& thr: threads)
        thr.join();

    long timeSum = 0;
    for (long& sum: sumsAcrossThreads)
        timeSum += sum;

    std::cout << "Average runs time: " << timeSum / threadsNum;

    return 0;
}