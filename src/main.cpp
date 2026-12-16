#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "cli.hpp"
#include "database.hpp"
#include "logger.hpp"
#include "student.hpp"
#include "student_repository.hpp"
#include "validator.hpp"

namespace {

void printUsage() {
    std::cout << "SIS - Student Information System v1.0\n"
                 "\n"
                 "Usage:\n"
                 "  sis add --id <id> --name <name> --surname <surname> --dept <department> --email <email>\n"
                 "  sis list\n"
                 "  sis update --id <id> [--name <name>] [--surname <surname>] [--dept <department>] [--email <email>]\n"
                 "  sis delete --id <id>\n"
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

bool hasOption(const sis::Command& command, const std::string& key) {
    return command.options.count(key) > 0;
}

sis::Student studentFromOptions(const sis::Command& command) {
    sis::Student student;
    student.id = sis::parseId(sis::requireOption(command, "id"));
    student.name = sis::requireOption(command, "name");
    student.surname = sis::requireOption(command, "surname");
    student.department = sis::requireOption(command, "dept");
    student.email = sis::requireOption(command, "email");
    sis::validateStudent(student);
    return student;
}

// Checks the optional fields of an update before connecting to the database.
void validateUpdateOptions(const sis::Command& command) {
    if (!hasOption(command, "name") && !hasOption(command, "surname") &&
        !hasOption(command, "dept") && !hasOption(command, "email")) {
        throw std::invalid_argument("update needs at least one of --name, --surname, --dept, --email");
    }
    if (hasOption(command, "name")) sis::validateText(command.options.at("name"), "name");
    if (hasOption(command, "surname")) sis::validateText(command.options.at("surname"), "surname");
    if (hasOption(command, "dept")) sis::validateText(command.options.at("dept"), "department");
    if (hasOption(command, "email")) sis::validateEmail(command.options.at("email"));
}

void applyChanges(sis::Student& student, const sis::Command& command) {
    if (hasOption(command, "name")) student.name = command.options.at("name");
    if (hasOption(command, "surname")) student.surname = command.options.at("surname");
    if (hasOption(command, "dept")) student.department = command.options.at("dept");
    if (hasOption(command, "email")) student.email = command.options.at("email");
}

int run(const sis::Command& command) {
    const std::string& name = command.name;
    if (name.empty() || name == "help") {
        printUsage();
        return 0;
    }
    if (name != "add" && name != "list" && name != "update" && name != "delete") {
        throw std::invalid_argument("unknown command '" + name + "'");
    }

    // Validate the input before opening a database connection.
    sis::Student newStudent;
    int id = 0;
    if (name == "add") {
        newStudent = studentFromOptions(command);
    } else if (name == "update" || name == "delete") {
        id = sis::parseId(sis::requireOption(command, "id"));
        sis::validateId(id);
        if (name == "update") {
            validateUpdateOptions(command);
        }
    }

    sis::Database db(sis::DbConfig::fromEnvironment());
    db.ensureSchema();
    sis::StudentRepository repository(db.connection());

    if (name == "add") {
        repository.add(newStudent);
        sis::Logger::info("added student " + std::to_string(newStudent.id));
        std::cout << "Student " << newStudent.id << " added." << std::endl;
    } else if (name == "list") {
        const std::vector<sis::Student> students = repository.list();
        sis::Logger::info("listed " + std::to_string(students.size()) + " students");
        printStudents(students);
    } else if (name == "update") {
        std::optional<sis::Student> student = repository.findById(id);
        if (!student || (applyChanges(*student, command), !repository.update(*student))) {
            throw std::runtime_error("no student with ID " + std::to_string(id));
        }
        sis::Logger::info("updated student " + std::to_string(id));
        std::cout << "Student " << id << " updated." << std::endl;
    } else {
        if (!repository.remove(id)) {
            throw std::runtime_error("no student with ID " + std::to_string(id));
        }
        sis::Logger::info("deleted student " + std::to_string(id));
        std::cout << "Student " << id << " deleted." << std::endl;
    }
    return 0;
}

}  // namespace

int main(int argc, char* argv[]) {
    try {
        return run(sis::parseArgs(argc, argv));
    } catch (const std::invalid_argument& e) {
        sis::Logger::error(std::string("invalid input: ") + e.what());
        std::cerr << "Error: " << e.what() << "\nRun 'sis help' for usage." << std::endl;
        return 1;
    } catch (const pqxx::broken_connection& e) {
        sis::Logger::error(std::string("connection failed: ") + e.what());
        std::cerr << "Error: cannot connect to the database: " << e.what() << std::endl;
        return 2;
    } catch (const std::exception& e) {
        sis::Logger::error(e.what());
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
