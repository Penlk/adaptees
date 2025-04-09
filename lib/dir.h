#pragma once
#include <string>
#include <filesystem>


inline std::vector<std::filesystem::path> Dir(const std::string& path, bool recursive=false) {
    std::vector<std::filesystem::path> result;

    if (recursive) {
        for (const auto& name : std::filesystem::recursive_directory_iterator(path)) {
            result.push_back(name.path());
        }
    } else {
        for (const auto& name : std::filesystem::directory_iterator(path)) {
            result.push_back(name.path());
        }
    }

    return result;
}
