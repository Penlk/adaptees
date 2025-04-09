#pragma once
#include <sstream>
#include <string>
#include "concept_range.h"

template<typename Stream>
struct Write {

    Write(Stream& stream, char del) : stream_(stream), delim_(del) {}

    char delim_;
    Stream& stream_;
};

template<Ranges Range, typename Stream>
bool operator|(Range&& range, Write<Stream>&& adap) {
    for (const auto& el : range) {
        adap.stream_ << el << adap.delim_;
    }

    return true;
}