#ifndef SIS_STUDENT_HPP
#define SIS_STUDENT_HPP

#include <string>

namespace sis {

// One student record: the fields required by the project.
struct Student {
    int id = 0;
    std::string name;
    std::string surname;
    std::string department;
    std::string email;
};

}  // namespace sis

#endif  // SIS_STUDENT_HPP
