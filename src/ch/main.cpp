#include "../graph.h"
#include "../log.h"
#include "graph_preprocessing.h"


namespace {
    const std::string kGraphPath = "graph/graph.txt";
}


int main() {
    setUpLogger();

    ::Graph g;
    std::fstream fstream(kGraphPath, std::ios_base::in);
    g.load(fstream);

    ch::GraphPreprocessing prep(&g);
    prep.runContraction();

    return 0;
}
