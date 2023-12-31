#include "socket_server.h"

#include "log.h"


int main() {
    setUpLogger();

    SocketServer server;
    server.start();
}