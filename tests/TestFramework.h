#pragma once
// A tiny header-only test harness, so you don't need GoogleTest yet.
//
//   TEST(lu_simple) { EXPECT_NEAR(x, 1.0, 1e-12); }
//
// Run all tests:          ./build/circuitsim_tests
// Run by name prefix:     ./build/circuitsim_tests dc_
//
// EXPECT_* failures are recorded and the test keeps going. An uncaught
// exception (e.g. "not implemented") fails the test and prints its message.

#include <cmath>
#include <exception>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace tf {

struct TestCase {
    std::string name;
    std::function<void()> fn;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

inline int& currentFailures() {
    static int n = 0;
    return n;
}

struct Registrar {
    Registrar(const char* name, std::function<void()> fn) { registry().push_back({name, std::move(fn)}); }
};

inline void reportFailure(const char* file, int line, const std::string& msg) {
    ++currentFailures();
    std::cout << "    " << file << ':' << line << ": " << msg << '\n';
}

inline int runAll(const std::string& prefix) {
    int passed = 0, failed = 0;
    for (const auto& t : registry()) {
        if (t.name.rfind(prefix, 0) != 0) continue;
        currentFailures() = 0;
        try {
            t.fn();
        } catch (const std::exception& e) {
            reportFailure("<test>", 0, std::string("uncaught exception: ") + e.what());
        } catch (...) {
            reportFailure("<test>", 0, "uncaught non-std exception");
        }
        if (currentFailures() == 0) {
            ++passed;
            std::cout << "[ PASS ] " << t.name << '\n';
        } else {
            ++failed;
            std::cout << "[ FAIL ] " << t.name << '\n';
        }
    }
    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    if (passed + failed == 0) {
        std::cout << "no tests match prefix '" << prefix << "'\n";
        return 1;
    }
    return failed == 0 ? 0 : 1;
}

}  // namespace tf

#define TF_CONCAT_(a, b) a##b
#define TF_CONCAT(a, b) TF_CONCAT_(a, b)

#define TEST(name)                                                   \
    static void name();                                              \
    static ::tf::Registrar TF_CONCAT(name, _registrar)(#name, name); \
    static void name()

#define EXPECT_TRUE(cond)                                                      \
    do {                                                                       \
        if (!(cond)) ::tf::reportFailure(__FILE__, __LINE__, "expected: " #cond); \
    } while (0)

#define EXPECT_NEAR(actual, expected, tol)                                          \
    do {                                                                            \
        const double tf_a_ = (actual), tf_e_ = (expected), tf_t_ = (tol);          \
        if (!(std::abs(tf_a_ - tf_e_) <= tf_t_)) {                                  \
            std::ostringstream tf_os_;                                              \
            tf_os_.precision(12);                                                   \
            tf_os_ << #actual << " = " << tf_a_ << ", expected " << tf_e_          \
                   << " (tol " << tf_t_ << ")";                                     \
            ::tf::reportFailure(__FILE__, __LINE__, tf_os_.str());                  \
        }                                                                           \
    } while (0)

#define EXPECT_THROW(stmt, ExType)                                                          \
    do {                                                                                    \
        try {                                                                               \
            stmt;                                                                           \
            ::tf::reportFailure(__FILE__, __LINE__, "expected " #ExType " from: " #stmt);   \
        } catch (const ExType&) {                                                           \
        } catch (const std::exception& tf_e_) {                                             \
            ::tf::reportFailure(__FILE__, __LINE__,                                         \
                                std::string("expected " #ExType ", got: ") + tf_e_.what()); \
        }                                                                                   \
    } while (0)
