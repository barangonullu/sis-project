#include <exception>
#include <iostream>

#include <pqxx/pqxx>

#include "database.hpp"

int main() {
    std::cout << "SIS - Student Information System v0.1" << std::endl;

    try {
        sis::Database db(sis::DbConfig::fromEnvironment());
        db.ensureSchema();
        std::cout << "Connected to database '" << db.connection().dbname() << "'" << std::endl;
    } catch (const pqxx::broken_connection& e) {
        std::cerr << "Error: cannot connect to the database: " << e.what() << std::endl;
        return 2;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
