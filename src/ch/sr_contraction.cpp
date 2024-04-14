#include "orig/graph.h"
#include "tools/log.h"
#include "single_contractor.h"
#include "independent_set_contractor.h"
#include "ch_graph.h"


namespace {
    const std::string kGraphPath = "graph/.graph";
    const std::string kCHGraphSavePath = "graph/.ch_graph";
}


int main() {
    setUpLogger();

    ::Graph g;
    std::fstream fstream(kGraphPath, std::ios_base::in);
    g.load(fstream);

    ch::SingleContractor contractor(&g, ch::SingleContractor::PriorityTerm::ED);
    //ch::IndependentSetContractor contractor(&g);
    //contractor.setUncontractedCoreSize(20000);
    contractor.run();
    auto* chGraph = contractor.getCHGraph();
    std::ofstream ofstream(kCHGraphSavePath);
    chGraph->save(ofstream);
    /*{
        auto* chGraph = contractor.getCHGraph();
        const std::string CHGraphSavePath = "graph/.ch_graph_40k_33percent";
        std::ofstream ofstream(CHGraphSavePath);
        chGraph->save(ofstream);
        delete chGraph;
    }*/

    /*contractor.setUncontractedCoreSize(30000);
    contractor.run();
    {
        auto* chGraph = contractor.getCHGraph();
        const std::string CHGraphSavePath = "graph/.ch_graph_30k_33percent";
        std::ofstream ofstream(CHGraphSavePath);
        chGraph->save(ofstream);
        delete chGraph;
    }

    contractor.setUncontractedCoreSize(20000);
    contractor.run();
    {
        auto* chGraph = contractor.getCHGraph();
        const std::string CHGraphSavePath = "graph/.ch_graph_20k_33percent";
        std::ofstream ofstream(CHGraphSavePath);
        chGraph->save(ofstream);
        delete chGraph;
    }*/

    return 0;
}
