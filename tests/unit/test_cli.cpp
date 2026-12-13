#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "cli.hpp"

namespace {

// Builds an argv array from strings, as the shell would pass it to main().
sis::Command parse(std::vector<std::string> args) {
    std::vector<char*> argv;
    for (auto& arg : args) {
        argv.push_back(arg.data());
    }
    return sis::parseArgs(static_cast<int>(argv.size()), argv.data());
}

}  // namespace

TEST(ParseArgs, NoCommandGivesEmptyName) {
    const sis::Command command = parse({"sis"});
    EXPECT_TRUE(command.name.empty());
    EXPECT_TRUE(command.options.empty());
}

TEST(ParseArgs, ParsesAddExampleFromProjectDescription) {
    const sis::Command command = parse({"sis", "add", "--id", "1001", "--name", "Ali",
                                        "--surname", "Yilmaz", "--dept", "CSE",
                                        "--email", "ali@school.edu"});
    EXPECT_EQ(command.name, "add");
    EXPECT_EQ(command.options.at("id"), "1001");
    EXPECT_EQ(command.options.at("name"), "Ali");
    EXPECT_EQ(command.options.at("surname"), "Yilmaz");
    EXPECT_EQ(command.options.at("dept"), "CSE");
    EXPECT_EQ(command.options.at("email"), "ali@school.edu");
}

TEST(ParseArgs, RejectsArgumentWithoutDashes) {
    EXPECT_THROW(parse({"sis", "add", "1001"}), std::invalid_argument);
}

TEST(ParseArgs, RejectsOptionWithoutValue) {
    EXPECT_THROW(parse({"sis", "delete", "--id"}), std::invalid_argument);
}

TEST(RequireOption, ReturnsValueOrThrows) {
    const sis::Command command = parse({"sis", "delete", "--id", "1001"});
    EXPECT_EQ(sis::requireOption(command, "id"), "1001");
    EXPECT_THROW(sis::requireOption(command, "name"), std::invalid_argument);
}

TEST(ParseId, ConvertsNumber) {
    EXPECT_EQ(sis::parseId("1001"), 1001);
}

TEST(ParseId, RejectsNonNumericText) {
    EXPECT_THROW(sis::parseId("abc"), std::invalid_argument);
    EXPECT_THROW(sis::parseId("12x"), std::invalid_argument);
    EXPECT_THROW(sis::parseId(""), std::invalid_argument);
}
