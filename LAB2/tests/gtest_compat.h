#ifndef GTEST_COMPAT_H
#define GTEST_COMPAT_H

#include <cmath>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct TestCaseEntry {
    std::string suite;
    std::string name;
    std::function<void()> fn;
};

inline std::vector<TestCaseEntry>& getTestRegistry() {
    static std::vector<TestCaseEntry> registry;
    return registry;
}

struct TestRegistrar {
    TestRegistrar(const char* suite, const char* name, std::function<void()> fn) {
        getTestRegistry().push_back({suite, name, fn});
    }
};

#define TEST(suite, name) \
    void test_##suite##_##name(); \
    static TestRegistrar reg_##suite##_##name(#suite, #name, test_##suite##_##name); \
    void test_##suite##_##name()

#define EXPECT_TRUE(cond) \
    do { if (!(cond)) { throw std::runtime_error("EXPECT_TRUE failed: " #cond); } } while(0)

#define EXPECT_FALSE(cond) \
    do { if (cond) { throw std::runtime_error("EXPECT_FALSE failed: " #cond); } } while(0)

#define EXPECT_EQ(a, b) \
    do { if (!((a) == (b))) { throw std::runtime_error("EXPECT_EQ failed: " #a " != " #b); } } while(0)

#define EXPECT_GT(a, b) \
    do { if (!((a) > (b))) { throw std::runtime_error("EXPECT_GT failed: " #a " <= " #b); } } while(0)

#define EXPECT_DOUBLE_EQ(a, b) \
    do { if (std::fabs((a) - (b)) > 1e-6) { throw std::runtime_error("EXPECT_DOUBLE_EQ failed"); } } while(0)

#define EXPECT_THROW(stmt, exc_type) \
    do { \
        bool caught = false; \
        try { stmt; } catch (const exc_type&) { caught = true; } \
        if (!caught) { throw std::runtime_error("EXPECT_THROW failed: expected " #exc_type); } \
    } while(0)

int main() {
    int passed = 0;
    int failed = 0;
    for (const auto& t : getTestRegistry()) {
        try {
            t.fn();
            std::cout << "[  PASSED  ] " << t.suite << "." << t.name << "\n";
            passed++;
        } catch (const std::exception& ex) {
            std::cout << "[  FAILED  ] " << t.suite << "." << t.name << " (" << ex.what() << ")\n";
            failed++;
        }
    }
    std::cout << "\nTotal: " << passed << " passed, " << failed << " failed.\n";
    return failed == 0 ? 0 : 1;
}

#endif
