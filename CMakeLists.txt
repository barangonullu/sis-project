cmake_minimum_required(VERSION 3.16)
project(sis VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

# Application code shared by the program and the tests.
add_library(sis_core STATIC
    src/cli.cpp
    src/database.cpp
    src/logger.cpp
    src/student_repository.cpp
    src/validator.cpp
)
target_include_directories(sis_core PUBLIC include)
target_link_libraries(sis_core PUBLIC PkgConfig::PQXX)
target_compile_options(sis_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)
target_compile_options(sis PRIVATE -Wall -Wextra -Wpedantic)

# Tests are built only where GoogleTest is installed (not inside the Docker image).
find_package(GTest)
if(GTest_FOUND)
    enable_testing()
    include(GoogleTest)

    add_executable(unit_tests
        tests/unit/test_validator.cpp
        tests/unit/test_cli.cpp
    )
    target_link_libraries(unit_tests PRIVATE sis_core GTest::gtest_main)
    gtest_discover_tests(unit_tests)
    
    add_executable(integration_tests
        tests/integration/test_student_repository.cpp
    )
    target_link_libraries(integration_tests PRIVATE sis_core GTest::gtest_main)
    gtest_discover_tests(integration_tests)
else()
    message(STATUS "GoogleTest not found: tests are not built")
endif()
