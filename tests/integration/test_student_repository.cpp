#include <algorithm>
#include <cstdlib>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>
#include <pqxx/pqxx>

#include "database.hpp"
#include "student.hpp"
#include "student_repository.hpp"

namespace {

// Tests only touch this ID range, so existing records are never changed.
constexpr int kFirstTestId = 900001;
constexpr int kLastTestId = 900099;

sis::Student makeStudent(int id, const std::string& email) {
    sis::Student student;
    student.id = id;
    student.name = "Test";
    student.surname = "Student";
    student.department = "CSE";
    student.email = email;
    return student;
}

class StudentRepositoryTest : public ::testing::Test {
protected:
    void SetUp() override {
        if (std::getenv("DB_HOST") == nullptr) {
            GTEST_SKIP() << "DB_HOST is not set, skipping database tests";
        }
        db_ = std::make_unique<sis::Database>(sis::DbConfig::fromEnvironment());
        db_->ensureSchema();
        repo_ = std::make_unique<sis::StudentRepository>(db_->connection());
        removeTestRows();
    }

    void TearDown() override {
        if (db_) {
            removeTestRows();
        }
    }

    void removeTestRows() {
        pqxx::work tx(db_->connection());
        tx.exec_params("DELETE FROM students WHERE id BETWEEN $1 AND $2", kFirstTestId, kLastTestId);
        tx.commit();
    }

    std::vector<int> testIdsInList() {
        std::vector<int> ids;
        for (const auto& student : repo_->list()) {
            if (student.id >= kFirstTestId && student.id <= kLastTestId) {
                ids.push_back(student.id);
            }
        }
        return ids;
    }

    std::unique_ptr<sis::Database> db_;
    std::unique_ptr<sis::StudentRepository> repo_;
};

}  // namespace

TEST_F(StudentRepositoryTest, AddedStudentCanBeFoundById) {
    repo_->add(makeStudent(900001, "t1@test.local"));

    const auto found = repo_->findById(900001);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->name, "Test");
    EXPECT_EQ(found->surname, "Student");
    EXPECT_EQ(found->department, "CSE");
    EXPECT_EQ(found->email, "t1@test.local");
}

TEST_F(StudentRepositoryTest, ListReturnsStudentsOrderedById) {
    repo_->add(makeStudent(900003, "t3@test.local"));
    repo_->add(makeStudent(900002, "t2@test.local"));

    EXPECT_EQ(testIdsInList(), (std::vector<int>{900002, 900003}));
}

TEST_F(StudentRepositoryTest, DuplicateIdIsRejectedAndRolledBack) {
    repo_->add(makeStudent(900001, "t1@test.local"));

    EXPECT_THROW(repo_->add(makeStudent(900001, "other@test.local")), std::runtime_error);
    EXPECT_EQ(repo_->findById(900001)->email, "t1@test.local");
}

TEST_F(StudentRepositoryTest, DuplicateEmailIsRejectedAndRolledBack) {
    repo_->add(makeStudent(900001, "same@test.local"));

    EXPECT_THROW(repo_->add(makeStudent(900002, "same@test.local")), std::runtime_error);
    EXPECT_FALSE(repo_->findById(900002).has_value());
}

TEST_F(StudentRepositoryTest, UpdateChangesStoredFields) {
    repo_->add(makeStudent(900001, "t1@test.local"));
    sis::Student changed = makeStudent(900001, "new@test.local");
    changed.department = "EEE";

    EXPECT_TRUE(repo_->update(changed));
    const auto found = repo_->findById(900001);
    EXPECT_EQ(found->email, "new@test.local");
    EXPECT_EQ(found->department, "EEE");
}

TEST_F(StudentRepositoryTest, UpdateOfMissingIdReturnsFalse) {
    EXPECT_FALSE(repo_->update(makeStudent(900050, "t50@test.local")));
}

TEST_F(StudentRepositoryTest, UpdateToExistingEmailIsRejectedAndRolledBack) {
    repo_->add(makeStudent(900001, "t1@test.local"));
    repo_->add(makeStudent(900002, "t2@test.local"));

    EXPECT_THROW(repo_->update(makeStudent(900002, "t1@test.local")), std::runtime_error);
    EXPECT_EQ(repo_->findById(900002)->email, "t2@test.local");
}

TEST_F(StudentRepositoryTest, RemoveDeletesStudent) {
    repo_->add(makeStudent(900001, "t1@test.local"));

    EXPECT_TRUE(repo_->remove(900001));
    EXPECT_FALSE(repo_->findById(900001).has_value());
}

TEST_F(StudentRepositoryTest, RemoveOfMissingIdReturnsFalse) {
    EXPECT_FALSE(repo_->remove(900050));
}
