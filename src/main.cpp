#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

#include <pqxx/pqxx>

#include "cli.hpp"
#include "database.hpp"
#include "student.hpp"
#include "student_repository.hpp"

namespace {

void printUsage() {
    std::cout << "SIS - Student Information System v0.1\n"
                 "\n"
                 "Usage:\n"
                 "  sis add --id <id> --name <name> --surname <surname> --dept <department> --email <email>\n"
                 "  sis list\n"
                 "  sis help\n";
}

void printStudents(const std::vector<sis::Student>& students) {
    if (students.empty()) {
        std::cout << "No students found." << std::endl;
        return;
    }
    std::cout << std::left << std::setw(8) << "ID" << std::setw(16) << "NAME"
              << std::setw(16) << "SURNAME" << std::setw(12) << "DEPT" << "EMAIL" << '\n';
    for (const auto& s : students) {
        std::cout << std::left << std::setw(8) << s.id << std::setw(16) << s.name
                  << std::setw(16) << s.surname << std::setw(12) << s.department << s.email << '\n';
    }
}

sis::Student studentFromOptions(const sis::Command& command) {
    sis::Student student;
    student.id = sis::parseId(sis::requireOption(command, "id"));
    student.name = sis::requireOption(command, "name");
    student.surname = sis::requireOption(command, "surname");
    student.department = sis::requireOption(command, "dept");
    student.email = sis::requireOption(command, "email");
    return student;
}

}  // namespace

int main(int argc, char* argv[]) {
    try {
        const sis::Command command = sis::parseArgs(argc, argv);

        if (command.name.empty() || command.name == "help") {
            printUsage();
            return 0;
        }
        if (command.name != "add" && command.name != "list") {
            throw std::invalid_argument("unknown command '" + command.name + "'");
        }

        // Check the input before opening a database connection.
        sis::Student student;
        if (command.name == "add") {
            student = studentFromOptions(command);
        }

        sis::Database db(sis::DbConfig::fromEnvironment());
        db.ensureSchema();
        sis::StudentRepository repository(db.connection());

        if (command.name == "add") {
            repository.add(student);
            std::cout << "Student " << student.id << " added." << std::endl;
        } else {
            printStudents(repository.list());
        }
    } catch (const std::invalid_argument& e) {
        std::cerr << "Error: " << e.what() << "\nRun 'sis help' for usage." << std::endl;
        return 1;
    } catch (const pqxx::broken_connection& e) {
        std::cerr << "Error: cannot connect to the database: " << e.what() << std::endl;
        return 2;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
