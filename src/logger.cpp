#include "logger.hpp"

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>

namespace sis {

void Logger::info(const std::string& message) {
    write("INFO", message);
}

void Logger::error(const std::string& message) {
    write("ERROR", message);
}

void Logger::write(const char* level, const std::string& message) {
    const char* path = std::getenv("LOG_FILE");
    if (path == nullptr || *path == '\0') {
        return;  // logging turned off
    }
    std::ofstream out(path, std::ios::app);
    if (!out) {
        return;  // a logging problem must not break the command
    }
    const std::time_t now = std::time(nullptr);
    std::tm utc{};
    gmtime_r(&now, &utc);
    out << std::put_time(&utc, "%Y-%m-%dT%H:%M:%SZ") << " [" << level << "] " << message << '\n';
}

}  // namespace sis
