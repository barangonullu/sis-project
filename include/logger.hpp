#ifndef SIS_LOGGER_HPP
#define SIS_LOGGER_HPP

#include <string>

namespace sis {

// Appends timestamped lines to the file named by LOG_FILE.
// If LOG_FILE is not set, logging is turned off.
class Logger {
public:
    static void info(const std::string& message);
    static void error(const std::string& message);

private:
    static void write(const char* level, const std::string& message);
};

}  // namespace sis

#endif  // SIS_LOGGER_HPP
