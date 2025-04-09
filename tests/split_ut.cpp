#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <fstream>
#include <cstdio>

TEST(ReadTest, ByNewLine) {
    std::vector<std::stringstream> files(2);
    files[0] << "1\n2\n3\n4\n5";
    files[1] << "6\n7\n8\n9\n10";
    auto result = AsDataFlow(files) | Split("\n") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("1", "2", "3", "4", "5", "6", "7", "8", "9", "10"));
}

TEST(ReadTest, BySpace) {
    std::vector<std::stringstream> files(2);
    files[0] << "1 2 3 4 5";
    files[1] << "6 7 8 9 10";
    auto result = AsDataFlow(files) | Split(" ") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("1", "2", "3", "4", "5", "6", "7", "8", "9", "10"));
}

TEST(ReadFile, ByStick) {
    {
        std::ofstream file("D:/TestFile");   
        file << "You|look||pretty\n";
    }

    {
        std::vector<std::ifstream> files;
        files.emplace_back(std::ifstream("D:/TestFile"));
        auto result = AsDataFlow(files) | Split("|") | AsVector();
        ASSERT_THAT(result, testing::ElementsAre("You", "look", "", "pretty\n"));
    }
   
    std::remove("D:/TestFile");
}
