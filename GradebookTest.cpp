#define CATCH_CONFIG_MAIN

#if defined(__has_include)
#if __has_include("catch.hpp")
#include "catch.hpp"
#elif __has_include("catch_amalgamated.hpp")
#include "catch_amalgamated.hpp"
#elif __has_include(<catch2/catch.hpp>)
#include <catch2/catch.hpp>
#elif __has_include(<catch2/catch_test_macros.hpp>)
#include <catch2/catch_test_macros.hpp>
#else
// Fallback stub when Catch2 headers are not available.
#include <vector>
#include <functional>
#include <iostream>
#include <cstdlib>

namespace catch_stub {
    inline std::vector<std::function<void()>>& tests() {
        static std::vector<std::function<void()>> t;
        return t;
    }
    inline void register_test(std::function<void()> f) {
        tests().push_back(std::move(f));
    }
}

#define CTOKENPASTE(a,b) a##b
#define CTOKENPASTE2(a,b) CTOKENPASTE(a,b)
#define UNIQUE_NAME(base) CTOKENPASTE2(base, __LINE__)

#define TEST_CASE(name) \
    static void UNIQUE_NAME(_test_)(); \
    static int UNIQUE_NAME(_reg_) = (catch_stub::register_test([]()->void{ UNIQUE_NAME(_test_)(); }), 0); \
    static void UNIQUE_NAME(_test_)()

#define REQUIRE(expr) \
    do { \
        if (!(expr)) { \
            std::cerr << "REQUIRE failed: " << #expr \
                      << " (" << __FILE__ << ":" << __LINE__ << ")" << std::endl; \
            std::exit(EXIT_FAILURE); \
        } \
    } while (0)

#endif
#else
#error "__has_include not supported"
#endif

#include <string>
#include "Gradebook.h"


// TEST CASES

TEST_CASE("Gradebook starts empty") {
    Gradebook gb;
    std::string r = gb.report();

    REQUIRE(r.find("Last_Name") != std::string::npos);
}

TEST_CASE("Add student works") {
    Gradebook gb;
    gb.addStudent("Bob", "Smith", "123");

    std::string r = gb.report();
    REQUIRE(r.find("Smith,Bob,123") != std::string::npos);
}

TEST_CASE("Add assignment works") {
    Gradebook gb;
    gb.addAssignment("Quiz 1", 100);

    std::string r = gb.report();
    REQUIRE(r.find("Quiz 1") != std::string::npos);
}

TEST_CASE("Enter grade works") {
    Gradebook gb;
    gb.addStudent("Bob", "Smith", "123");
    gb.addAssignment("Quiz 1", 100);

    gb.enterGrade("123", "Quiz 1", 90);

    std::string r = gb.report();
    REQUIRE(r.find("90") != std::string::npos);
}

TEST_CASE("Missing grades show none") {
    Gradebook gb;
    gb.addStudent("Bob", "Smith", "123");
    gb.addAssignment("Quiz 1", 100);

    std::string r = gb.report();
    REQUIRE(r.find("none") != std::string::npos);
}

TEST_CASE("Multiple students and assignments") {
    Gradebook gb;

    gb.addStudent("Alice", "A", "1");
    gb.addStudent("Bob", "B", "2");

    gb.addAssignment("HW", 50);
    gb.addAssignment("Exam", 100);

    gb.enterGrade("1", "HW", 45);
    gb.enterGrade("2", "Exam", 88);

    std::string r = gb.report();

    REQUIRE(r.find("45") != std::string::npos);
    REQUIRE(r.find("88") != std::string::npos);
}