#include "socket_server.h"
#include "tools/input_parser.h"
#include "tools/log.h"


int main(int argc, char **argv) {
    setUpLogger();

    InputParser input(argc, argv);
    if (input.cmdOptionExists("-h") || input.cmdOptionExists("--help")){
        std::cout << "Usage: ./ship-routing-server --graph-file file_path --ch-graph-file file_path --coastlines-file file_path [options]\n\n";
        std::cout << "Options:\n";
        std::cout << "-h, --help        Displays this help.\n";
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
    const std::string &coastlinesFilename = input.getCmdOption("--coastlines-file");
    if (coastlinesFilename.empty()){
        std::cerr << "No path provided to coastlines file.\n";
        return 1;
    }

    SocketServer server;
    server.start(graphFilename, chGraphFilename, coastlinesFilename);
}