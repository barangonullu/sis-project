#ifndef SIS_DATABASE_HPP
#define SIS_DATABASE_HPP

#include <string>

#include <pqxx/pqxx>

namespace sis {

// Connection settings read from environment variables.
struct DbConfig {
    std::string host;
    std::string port;
    std::string name;
    std::string user;
    std::string password;

    static DbConfig fromEnvironment();
    std::string connectionString() const;
};

// Owns the PostgreSQL connection.
class Database {
public:
    explicit Database(const DbConfig& config);

    pqxx::connection& connection();

    // Creates the students table if it does not exist yet.
    void ensureSchema();

private:
    pqxx::connection conn_;
};

}  // namespace sis

#endif  // SIS_DATABASE_HPP
