#include "validator.hpp"

#include <regex>
#include <stdexcept>

namespace sis {

namespace {

// Limits match the column sizes of the students table.
constexpr std::size_t kMaxTextLength = 50;
constexpr std::size_t kMaxEmailLength = 100;

bool isBlank(const std::string& value) {
    return value.find_first_not_of(" \t\r\n") == std::string::npos;
}

}  // namespace

void validateId(int id) {
    if (id <= 0) {
        throw std::invalid_argument("ID must be a positive number");
    }
}

void validateText(const std::string& value, const std::string& field) {
    if (isBlank(value)) {
        throw std::invalid_argument(field + " must not be empty");
    }
    if (value.size() > kMaxTextLength) {
        throw std::invalid_argument(field + " must be at most " +
                                    std::to_string(kMaxTextLength) + " characters");
    }
}

void validateEmail(const std::string& email) {
    static const std::regex pattern(R"(^[^@\s]+@[^@\s]+\.[^@\s]+$)");
    if (email.size() > kMaxEmailLength || !std::regex_match(email, pattern)) {
        throw std::invalid_argument("invalid email address '" + email + "'");
    }
}

void validateStudent(const Student& student) {
    validateId(student.id);
    validateText(student.name, "name");
    validateText(student.surname, "surname");
    validateText(student.department, "department");
    validateEmail(student.email);
}

}  // namespace sis
