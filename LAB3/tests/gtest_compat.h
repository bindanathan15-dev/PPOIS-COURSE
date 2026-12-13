#ifndef GTEST_COMPAT_H
#define GTEST_COMPAT_H

#include <cmath>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace gtest_compat {
struct TestCase {
    std::string suite;
    std::string name;
    std::function<void()> fn;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

struct Registrar {
    Registrar(const char* suite, const char* name, std::function<void()> fn) {
        registry().push_back({suite, name, std::move(fn)});
    }
};

class AssertionFailure : public std::runtime_error {
public:
    explicit AssertionFailure(const std::string& msg) : std::runtime_error(msg) {}
};

inline void fail(const char* file, int line, const std::string& msg) {
    std::ostringstream oss;
    oss << file << ":" << line << ": Failure: " << msg;
    throw AssertionFailure(oss.str());
}
} // namespace gtest_compat

#define TEST(suite, name) \
    static void suite##_##name##_Impl(); \
    static ::gtest_compat::Registrar suite##_##name##_Reg(#suite, #name, &suite##_##name##_Impl); \
    static void suite##_##name##_Impl()

#define EXPECT_TRUE(cond) \
    do { if (!(cond)) ::gtest_compat::fail(__FILE__, __LINE__, "Expected true: " #cond); } while (0)

#define EXPECT_FALSE(cond) \
    do { if ((cond)) ::gtest_compat::fail(__FILE__, __LINE__, "Expected false: " #cond); } while (0)

#define EXPECT_EQ(a, b) \
    do { if (!((a) == (b))) ::gtest_compat::fail(__FILE__, __LINE__, "Expected equality: " #a " == " #b); } while (0)

#define EXPECT_GT(a, b) \
    do { if (!((a) > (b))) ::gtest_compat::fail(__FILE__, __LINE__, "Expected greater: " #a " > " #b); } while (0)

#define EXPECT_DOUBLE_EQ(a, b) \
    do { if (std::fabs((a) - (b)) > 1e-6) ::gtest_compat::fail(__FILE__, __LINE__, "Expected double eq: " #a " ~= " #b); } while (0)

#define EXPECT_THROW(stmt, exc_type) \
    do { \
        bool caught = false; \
        try { stmt; } catch (const exc_type&) { caught = true; } \
        catch (...) { ::gtest_compat::fail(__FILE__, __LINE__, "Wrong exception type for: " #stmt); } \
        if (!caught) ::gtest_compat::fail(__FILE__, __LINE__, "Expected exception " #exc_type " for: " #stmt); \
    } while (0)

int main() {
    int passed = 0;
    int failed = 0;
    for (const auto& t : ::gtest_compat::registry()) {
        try {
            t.fn();
            std::cout << "[  PASSED  ] " << t.suite << "." << t.name << "\n";
            passed++;
        } catch (const std::exception& ex) {
            std::cout << "[  FAILED  ] " << t.suite << "." << t.name << "\n  " << ex.what() << "\n";
            failed++;
        }
    }
    std::cout << "Total: " << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}

#endif
