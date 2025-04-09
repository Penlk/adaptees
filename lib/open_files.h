#pragma once

#include <fstream>
#include "concept_range.h"

struct OpenFiles {};

template<Ranges Range>

requires requires(Range range) 
{std::same_as<std::decay_t<decltype(*range.begin())>,  std::filesystem::path>;}

std::vector<std::ifstream> operator|(Range&& range, OpenFiles) {
    std::vector<std::ifstream> result;

    for (const auto& name : range) {
        result.emplace_back(std::ifstream(name));
    }

    return std::move(result);
}