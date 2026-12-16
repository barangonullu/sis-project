#include "database.hpp"

#include <cstdlib>
#include <stdexcept>

namespace sis {

namespace {

std::string requireEnv(const char* name) {
    const char* value = std::getenv(name);
    if (value == nullptr || *value == '\0') {
        throw std::runtime_error(std::string("environment variable ") + name + " is not set");
    }
    return value;
}

std::string envOrDefault(const char* name, const std::string& fallback) {
    const char* value = std::getenv(name);
    return (value == nullptr || *value == '\0') ? fallback : value;
}

}  // namespace

DbConfig DbConfig::fromEnvironment() {
    DbConfig config;
    config.host = requireEnv("DB_HOST");
    config.port = envOrDefault("DB_PORT", "5432");
    config.name = requireEnv("POSTGRES_DB");
    config.user = requireEnv("POSTGRES_USER");
    config.password = requireEnv("POSTGRES_PASSWORD");
    return config;
}

std::string DbConfig::connectionString() const {
    return "host=" + host + " port=" + port + " dbname=" + name +
           " user=" + user + " password=" + password;
}

Database::Database(const DbConfig& config) : conn_(config.connectionString()) {}

pqxx::connection& Database::connection() {
    return conn_;
}

void Database::ensureSchema() {
    pqxx::work tx(conn_);
    tx.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "  id         INTEGER PRIMARY KEY,"
        "  name       VARCHAR(50)  NOT NULL,"
        "  surname    VARCHAR(50)  NOT NULL,"
        "  department VARCHAR(50)  NOT NULL,"
        "  email      VARCHAR(100) NOT NULL UNIQUE"
        ")");
    tx.commit();
}

}  // namespace sis
