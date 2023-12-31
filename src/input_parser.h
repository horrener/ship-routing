#ifndef SHIP_ROUTING_INPUT_PARSER_H
#define SHIP_ROUTING_INPUT_PARSER_H

#include <vector>
#include <string>
#include <algorithm>


// https://stackoverflow.com/questions/865668/parsing-command-line-arguments-in-c
class InputParser{
public:
    InputParser(int &argc, char **argv);

    [[nodiscard]] const std::string& getCmdOption(const std::string &option) const;
    [[nodiscard]] bool cmdOptionExists(const std::string &option) const;
private:
    std::vector<std::string> tokens;
};

#endif //SHIP_ROUTING_INPUT_PARSER_H
