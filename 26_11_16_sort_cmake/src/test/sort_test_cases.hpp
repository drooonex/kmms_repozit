#pragma once

#include <gtest/gtest.h>
#include <algorithm>
#include <limits>
#include <vector>

using SortFunction = void (*)(int*, int);

inline void check_sort(SortFunction sort, std::vector<int> values) {
    std::vector<int> expected = values;
    std::sort(expected.begin(), expected.end());
    sort(values.empty() ? nullptr : values.data(), static_cast<int>(values.size()));
    EXPECT_EQ(values, expected);
}

#define SORT_TEST_CASES(name, function) \
    TEST(name, Ordinary) { \
        check_sort(function, {1, 8, 2, 5, 3, 11}); \
    } \
    TEST(name, ReverseWithDuplicatesAndNegatives) { \
        check_sort(function, {9, 4, 4, 0, -2, -2, -10}); \
    } \
    TEST(name, BoundaryValues) { \
        check_sort(function, {}); \
        check_sort(function, {42}); \
        check_sort(function, {std::numeric_limits<int>::max(), 0, \
                              std::numeric_limits<int>::min()}); \
    }
