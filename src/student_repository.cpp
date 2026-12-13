#include "student_repository.hpp"

#include <stdexcept>
#include <string>

namespace sis {

StudentRepository::StudentRepository(pqxx::connection& conn) : conn_(conn) {}

void StudentRepository::add(const Student& student) {
    pqxx::work tx(conn_);
    try {
        tx.exec_params(
            "INSERT INTO students (id, name, surname, department, email) "
            "VALUES ($1, $2, $3, $4, $5)",
            student.id, student.name, student.surname, student.department, student.email);
    } catch (const pqxx::unique_violation&) {
        // tx is not committed, so the insert is rolled back.
        throw std::runtime_error("a student with ID " + std::to_string(student.id) +
                                 " or email " + student.email + " already exists");
    }
    tx.commit();
}

std::vector<Student> StudentRepository::list() {
    pqxx::read_transaction tx(conn_);
    const pqxx::result rows =
        tx.exec("SELECT id, name, surname, department, email FROM students ORDER BY id");

    std::vector<Student> students;
    students.reserve(rows.size());
    for (const auto& row : rows) {
        Student student;
        student.id = row[0].as<int>();
        student.name = row[1].as<std::string>();
        student.surname = row[2].as<std::string>();
        student.department = row[3].as<std::string>();
        student.email = row[4].as<std::string>();
        students.push_back(student);
    }
    tx.commit();
    return students;
}

}  // namespace sis
