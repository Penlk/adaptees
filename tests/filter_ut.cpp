#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cctype>

TEST(FilterTest, FilterEven) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input) | Filter([](int x) { return x % 2 == 0; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(2, 4));
}

TEST(FilterTest, FilterUpperCase) {
    std::vector<std::string> input = {"hello", "world", "HELLO", "WORLD"};
    auto result =
        AsDataFlow(input)
            | Filter([](const std::string& x) { return std::all_of(x.begin(), x.end(), [](char c) { return std::isupper(c); }); })
            | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("HELLO", "WORLD"));
}

TEST(FilterTest, FilterSquare) {
    std::vector<int> input = {0, 1, 5, 3, 16, -1};
    
    auto result = AsDataFlow(input)
    | Filter([](int num) {
        bool result = false;
        for (int i = 0; i <= num; ++i) {
            if (i * i == num) {
                result = true;
                break;
            }
        }
        return result;
    }) | Transform([](int x){return x / 2;}) | AsVector();

    ASSERT_THAT(result, testing::ElementsAre(0, 0, 8));
}

TEST(FilterTest, FilterUpperCaseStrings) {
    std::vector<std::string> input = {"hello", "world", "HELLO", "WORLD"};
    
    auto result = AsDataFlow(input)
    | Filter([](const std::string& s) {
        return std::all_of(s.begin(), s.end(), [](char c) {
            return static_cast<bool>(std::isupper(c));
        });
    }) | AsVector();
    
    ASSERT_THAT(result, testing::ElementsAre("HELLO", "WORLD"));
}