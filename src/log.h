#ifndef SHIP_ROUTING_LOG_H
#define SHIP_ROUTING_LOG_H

#include "easyloggingpp/easylogging++.h"

INITIALIZE_EASYLOGGINGPP

void setUpLogger()
{
    el::Configurations defaultConf;
    defaultConf.setToDefault();
    defaultConf.set(el::Level::Global,
                    el::ConfigurationType::Format, "%datetime{%H:%m:%s} [%level] %thread %msg");
    defaultConf.set(el::Level::Global,
                    el::ConfigurationType::ToFile, "false");
    el::Loggers::reconfigureLogger("default", defaultConf);
}
#endif //SHIP_ROUTING_LOG_H
