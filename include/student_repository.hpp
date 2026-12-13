#ifndef SIS_STUDENT_REPOSITORY_HPP
#define SIS_STUDENT_REPOSITORY_HPP

#include <optional>
#include <vector>

#include <pqxx/pqxx>

#include "student.hpp"

namespace sis {

// Runs the SQL for student records. Each operation uses its own transaction.
class StudentRepository {
public:
    explicit StudentRepository(pqxx::connection& conn);

    void add(const Student& student);
    std::vector<Student> list();
    std::optional<Student> findById(int id);
    bool update(const Student& student);  // false if the ID does not exist
    bool remove(int id);                  // false if the ID does not exist

private:
    pqxx::connection& conn_;
};

}  // namespace sis

#endif  // SIS_STUDENT_REPOSITORY_HPP
