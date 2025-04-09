#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <vector>

TEST(DirTest, RootFolderWithoutRec) {
    std::string path = "D:/Projects/Labs/OP/labwork8-Penlk";

    auto result = Dir(path) | 
    Transform([](std::filesystem::path& file) {return file.string();}) | AsVector();

    std::vector<std::string> name_files;
    for (const auto& name : std::filesystem::directory_iterator(path)) {
        name_files.emplace_back(name.path().string());
    }

    ASSERT_THAT(result, testing::ElementsAreArray(name_files));
}
TEST(DirTest, RootFolderWithRec) {
    std::string path = "D:/Projects/Labs/OP/labwork8-Penlk/";

    auto result = Dir(path, true) | Filter([](const std::filesystem::path& path){
        for (const auto& part : path) {
            if (part == "build") return false;
        }

        return true;
    }) 
    | Transform([](const std::filesystem::path& file) {return file.string();}) | AsVector();

    std::vector<std::string> name_files;
    for (const auto& name : std::filesystem::recursive_directory_iterator(path)) {   
        bool flag = false;
        for (const auto& part : name.path()) {
            if (part == "build") {
                flag = true;
                break;
            }
        }      

        if (flag) continue;

        name_files.emplace_back(name.path().string());
    }

    ASSERT_THAT(result, testing::ElementsAreArray(name_files));
}