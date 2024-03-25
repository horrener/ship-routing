#ifndef SHIP_ROUTING_SOCKET_SERVER_H
#define SHIP_ROUTING_SOCKET_SERVER_H

#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>

#include "orig/graph.h"
#include "preprocessing/node_generator.h"
#include "ch/ch_graph.h"

#include "nlohmann/json.hpp"


class SocketServer {
public:
    SocketServer();
    ~SocketServer();

    void start(const std::string& graphPath, const std::string& chGraphPath, const std::string& coastlinesPath);
    void stop();

private:
    static std::vector<nlohmann::ordered_json> nodesToJsonObjs(const std::vector<Node>& nodes);
    static std::vector<nlohmann::ordered_json> edgesToJsonObjs(const std::vector<Edge>& edges);
    void loadCoastlines();

    void onOpen(websocketpp::connection_hdl hdl);
    void onMessage(websocketpp::connection_hdl hdl, websocketpp::server<websocketpp::config::asio>::message_ptr msg);

    websocketpp::server<websocketpp::config::asio> _server;
    std::vector<websocketpp::connection_hdl> _connections;

    Graph _g;
    ch::CHGraph _chG;

    bool _isCoastlinesLoaded = false;
    NodeGenerator _generator;

    std::string _coastlinesPath;
};

#endif //SHIP_ROUTING_SOCKET_SERVER_H
