#include "cli.hpp"

#include <stdexcept>

namespace sis {

Command parseArgs(int argc, char* argv[]) {
    Command command;
    if (argc < 2) {
        return command;  // no command given
    }
    command.name = argv[1];

    for (int i = 2; i < argc; ++i) {
        const std::string key = argv[i];
        if (key.size() <= 2 || key.compare(0, 2, "--") != 0) {
            throw std::invalid_argument("unexpected argument '" + key + "'");
        }
        if (i + 1 >= argc) {
            throw std::invalid_argument("missing value for " + key);
        }
        command.options[key.substr(2)] = argv[++i];
    }
    return command;
}

std::string requireOption(const Command& command, const std::string& key) {
    const auto it = command.options.find(key);
    if (it == command.options.end()) {
        throw std::invalid_argument("missing required option --" + key);
    }
    return it->second;
}

int parseId(const std::string& text) {
    std::size_t used = 0;
    int value = 0;
    try {
        value = std::stoi(text, &used);
    } catch (const std::exception&) {
        throw std::invalid_argument("ID must be a number, got '" + text + "'");
    }
    if (used != text.size()) {
        throw std::invalid_argument("ID must be a number, got '" + text + "'");
    }
    return value;
}

}  // namespace sis
