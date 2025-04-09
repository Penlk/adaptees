#pragma once
#include <optional>
#include "filter.h"
#include "transform.h"
#include "concept_range.h"

template<typename T>
struct FilterDropNullopt {
    bool operator()(const std::optional<T>& value) const {
        return value ? true : false;
    }
};

template<typename T>
struct TransformDropNullopt {
    T operator()(const std::optional<T>& opt) const {
        return opt.value();
    }
};

struct DropNullopt {};

template<Ranges Range>
auto operator|(Range&& range, DropNullopt) {
    using value_type = typename std::decay_t<decltype(*range.begin())>::value_type;
    return range | Filter(FilterDropNullopt<value_type>()) | Transform(TransformDropNullopt<value_type>());
}