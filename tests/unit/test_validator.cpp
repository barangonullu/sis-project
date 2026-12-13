#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include "student.hpp"
#include "validator.hpp"

namespace {

sis::Student validStudent() {
    // Example student from the project description.
    sis::Student student;
    student.id = 1001;
    student.name = "Ali";
    student.surname = "Yilmaz";
    student.department = "CSE";
    student.email = "ali@school.edu";
    return student;
}

}  // namespace

TEST(ValidateId, AcceptsPositiveId) {
    EXPECT_NO_THROW(sis::validateId(1001));
}

TEST(ValidateId, RejectsZeroAndNegativeId) {
    EXPECT_THROW(sis::validateId(0), std::invalid_argument);
    EXPECT_THROW(sis::validateId(-5), std::invalid_argument);
}

TEST(ValidateText, RejectsEmptyAndBlankText) {
    EXPECT_THROW(sis::validateText("", "name"), std::invalid_argument);
    EXPECT_THROW(sis::validateText("   ", "name"), std::invalid_argument);
}

TEST(ValidateText, RejectsTextLongerThanColumn) {
    EXPECT_NO_THROW(sis::validateText(std::string(50, 'a'), "name"));
    EXPECT_THROW(sis::validateText(std::string(51, 'a'), "name"), std::invalid_argument);
}

TEST(ValidateEmail, AcceptsValidEmail) {
    EXPECT_NO_THROW(sis::validateEmail("ali@school.edu"));
    EXPECT_NO_THROW(sis::validateEmail("ali.yilmaz@school.edu"));
}

TEST(ValidateEmail, RejectsInvalidEmail) {
    EXPECT_THROW(sis::validateEmail("not-an-email"), std::invalid_argument);
    EXPECT_THROW(sis::validateEmail("ali@"), std::invalid_argument);
    EXPECT_THROW(sis::validateEmail("@school.edu"), std::invalid_argument);
    EXPECT_THROW(sis::validateEmail("ali yilmaz@school.edu"), std::invalid_argument);
}

TEST(ValidateStudent, AcceptsValidStudent) {
    EXPECT_NO_THROW(sis::validateStudent(validStudent()));
}

TEST(ValidateStudent, RejectsStudentWithInvalidField) {
    sis::Student student = validStudent();
    student.email = "wrong";
    EXPECT_THROW(sis::validateStudent(student), std::invalid_argument);
}
