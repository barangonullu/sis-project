#ifndef SIS_CLI_HPP
#define SIS_CLI_HPP

#include <map>
#include <string>

namespace sis {

// A parsed command line: the command name and its --key value options.
struct Command {
    std::string name;
    std::map<std::string, std::string> options;
};

// Parses "sis <command> --key value ...". Throws std::invalid_argument on bad input.
Command parseArgs(int argc, char* argv[]);

// Returns the value of a required option or throws std::invalid_argument.
std::string requireOption(const Command& command, const std::string& key);

// Converts an ID string to an integer or throws std::invalid_argument.
int parseId(const std::string& text);

}  // namespace sis

#endif  // SIS_CLI_HPP
