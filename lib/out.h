#pragma once
#include <string>
#include "concept_range.h"

template<typename T>
concept IsOutput = requires(T value) {value << std::string();};

template<IsOutput T>
struct Out {
    Out(T& stream) : stream_(stream) {}

    T& stream_;
};

template<Ranges Range, IsOutput Stream>
void operator|(const Range& range, Out<Stream>&& adapter) {
    for (const auto& value : range) {
        adapter.stream_ << value;
    }
}

template<Ranges Range, IsOutput Stream>
void operator|(Range&& range, Out<Stream>&& adapter) {
    for (const auto& value : range) {
        adapter.stream_ << value;
    }
}