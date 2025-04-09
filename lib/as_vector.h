#include <vector>
#include <iterator>
#include <type_traits>
#include "concept_range.h"

struct AsVector {};

template<Ranges Range>
auto operator|(Range& range, AsVector) {    
    using result_type = std::decay_t<decltype(*std::begin(range))>;
    
    std::vector<result_type> result;
    
    for (const auto& item : range) {
        result.push_back(item);
    }

    return result;
}

template<Ranges Range>
auto operator|(Range&& range, AsVector) {    
    using result_type = std::decay_t<decltype(*std::begin(range))>;
    
    std::vector<result_type> result;
    
    for (auto&& item : range) {
        result.emplace_back(std::move(item));
    }

    return result;
}

template<Ranges Range>
auto operator|(const Range& range, AsVector) {    
    using result_type = std::decay_t<decltype(*std::begin(range))>;
    
    std::vector<result_type> result;
    
    for (const auto& item : range) {
        result.push_back(item);
    }

    return result;
}