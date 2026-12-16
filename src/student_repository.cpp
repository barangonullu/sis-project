#include "student_repository.hpp"

#include <stdexcept>
#include <string>

namespace sis {

namespace {

Student toStudent(const pqxx::row& row) {
    Student student;
    student.id = row[0].as<int>();
    student.name = row[1].as<std::string>();
    student.surname = row[2].as<std::string>();
    student.department = row[3].as<std::string>();
    student.email = row[4].as<std::string>();
    return student;
}

}  // namespace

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
    tx.commit();

    std::vector<Student> students;
    students.reserve(rows.size());
    for (const auto& row : rows) {
        students.push_back(toStudent(row));
    }
    return students;
}

std::optional<Student> StudentRepository::findById(int id) {
    pqxx::read_transaction tx(conn_);
    const pqxx::result rows = tx.exec_params(
        "SELECT id, name, surname, department, email FROM students WHERE id = $1", id);
    tx.commit();

    if (rows.empty()) {
        return std::nullopt;
    }
    return toStudent(rows[0]);
}

bool StudentRepository::update(const Student& student) {
    pqxx::work tx(conn_);
    pqxx::result result;
    try {
        result = tx.exec_params(
            "UPDATE students SET name = $2, surname = $3, department = $4, email = $5 "
            "WHERE id = $1",
            student.id, student.name, student.surname, student.department, student.email);
    } catch (const pqxx::unique_violation&) {
        // tx is not committed, so the update is rolled back.
        throw std::runtime_error("email " + student.email + " is already used by another student");
    }
    tx.commit();
    return result.affected_rows() > 0;
}

bool StudentRepository::remove(int id) {
    pqxx::work tx(conn_);
    const pqxx::result result = tx.exec_params("DELETE FROM students WHERE id = $1", id);
    tx.commit();
    return result.affected_rows() > 0;
}

}  // namespace sis
