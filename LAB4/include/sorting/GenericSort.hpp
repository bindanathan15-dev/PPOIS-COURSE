#ifndef GENERIC_SORT_HPP
#define GENERIC_SORT_HPP

#include <cstddef>
#include <functional>
#include <ostream>
#include <string>
#include <utility>
#include <vector>

namespace lab4 {

// Custom user-defined class to demonstrate generic sorting on objects
class StudentRecord {
private:
    std::string name;
    double gpa;
    int groupNumber;

public:
    StudentRecord() : name(""), gpa(0.0), groupNumber(0) {}
    StudentRecord(std::string name, double gpa, int groupNumber)
        : name(std::move(name)), gpa(gpa), groupNumber(groupNumber) {}

    const std::string& getName() const { return name; }
    double getGpa() const { return gpa; }
    int getGroupNumber() const { return groupNumber; }

    bool operator<(const StudentRecord& other) const {
        if (gpa != other.gpa) {
            return gpa < other.gpa;
        }
        return name < other.name;
    }

    bool operator>(const StudentRecord& other) const { return other < *this; }
    bool operator==(const StudentRecord& other) const {
        return name == other.name && gpa == other.gpa && groupNumber == other.groupNumber;
    }
    bool operator!=(const StudentRecord& other) const { return !(*this == other); }

    friend std::ostream& operator<<(std::ostream& os, const StudentRecord& s) {
        os << s.name << " (GPA: " << s.gpa << ", Gr: " << s.groupNumber << ")";
        return os;
    }
};

// ============================================================================
// Algorithm 1: Comb Sort (for C-style arrays and std::vector)
// ============================================================================
template <typename T, typename Compare = std::less<T>>
void combSort(T* arr, std::size_t size, Compare comp = Compare()) {
    if (arr == nullptr || size < 2) {
        return;
    }
    const double shrinkFactor = 1.3;
    std::size_t gap = size;
    bool sorted = false;

    while (!sorted) {
        gap = static_cast<std::size_t>(static_cast<double>(gap) / shrinkFactor);
        if (gap <= 1) {
            gap = 1;
            sorted = true;
        }

        for (std::size_t i = 0; i + gap < size; ++i) {
            if (comp(arr[i + gap], arr[i])) {
                std::swap(arr[i], arr[i + gap]);
                sorted = false;
            }
        }
    }
}

template <typename T, typename Compare = std::less<T>>
void combSort(std::vector<T>& vec, Compare comp = Compare()) {
    if (!vec.empty()) {
        combSort(vec.data(), vec.size(), comp);
    }
}

// ============================================================================
// Algorithm 2: Tournament Sort (for C-style arrays and std::vector)
// ============================================================================
template <typename T, typename Compare = std::less<T>>
void tournamentSort(T* arr, std::size_t size, Compare comp = Compare()) {
    if (arr == nullptr || size < 2) {
        return;
    }

    std::size_t leafCount = 1;
    while (leafCount < size) {
        leafCount *= 2;
    }

    // Store indices into arr; -1 represents an empty/exhausted slot (+infinity)
    std::vector<int> tree(2 * leafCount, -1);
    for (std::size_t i = 0; i < size; ++i) {
        tree[leafCount + i] = static_cast<int>(i);
    }

    auto betterIndex = [&](int leftIdx, int rightIdx) -> int {
        if (leftIdx == -1) return rightIdx;
        if (rightIdx == -1) return leftIdx;
        return comp(arr[rightIdx], arr[leftIdx]) ? rightIdx : leftIdx;
    };

    for (std::size_t i = leafCount - 1; i >= 1; --i) {
        tree[i] = betterIndex(tree[2 * i], tree[2 * i + 1]);
    }

    std::vector<T> result;
    result.reserve(size);

    for (std::size_t step = 0; step < size; ++step) {
        int winnerIdx = tree[1];
        result.push_back(arr[winnerIdx]);

        // Remove winner leaf and update path to root
        std::size_t pos = leafCount + static_cast<std::size_t>(winnerIdx);
        tree[pos] = -1;
        while (pos > 1) {
            pos /= 2;
            tree[pos] = betterIndex(tree[2 * pos], tree[2 * pos + 1]);
        }
    }

    for (std::size_t i = 0; i < size; ++i) {
        arr[i] = std::move(result[i]);
    }
}

template <typename T, typename Compare = std::less<T>>
void tournamentSort(std::vector<T>& vec, Compare comp = Compare()) {
    if (!vec.empty()) {
        tournamentSort(vec.data(), vec.size(), comp);
    }
}

} // namespace lab4

#endif
