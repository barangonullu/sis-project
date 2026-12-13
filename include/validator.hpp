#ifndef SIS_VALIDATOR_HPP
#define SIS_VALIDATOR_HPP

#include <string>

#include "student.hpp"

namespace sis {

// Each function throws std::invalid_argument with a clear message.
void validateId(int id);
void validateText(const std::string& value, const std::string& field);
void validateEmail(const std::string& email);
void validateStudent(const Student& student);

}  // namespace sis

#endif  // SIS_VALIDATOR_HPP
