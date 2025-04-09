#pragma once
#include <expected>
#include "filter.h"
#include "transform.h"
#include "concept_range.h"

template<typename T, typename E>
struct FuncSplitExpectedFilter {
    bool operator()(const std::expected<T, E>& value) const {
        return value ? true : false;
    }
};

template<typename T, typename E>
struct NotFuncSplitExpectedFilter {
    bool operator()(const std::expected<T, E>& value) const {
        return value ? false : true;
    }
};

template<typename T, typename E>
struct NotFuncSplitExpectedTransform {
    E operator()(const std::expected<T, E>& value) const {
        return value.error();
    }
};


struct SplitExpected {};

template<Ranges Range>
auto operator|(Range&& range, SplitExpected) {
    using opt = std::decay_t<decltype(*range.begin())>;
    using value_type = typename opt::value_type;
    using error_type = typename opt::error_type;


    // auto good_flow = range | Filter(FuncSplitExpectedFilter<value_type, error_type>());
    // auto bad_flow = range | Filter(NotFuncSplitExpectedFilter<value_type, error_type>())
    //                       | Transform(NotFuncSplitExpectedTransform<value_type, error_type>());

    std::vector<opt> good_flow;
    std::vector<error_type> bad_flow;

    for (const auto& el : range) {
        if (el) {
            good_flow.push_back(el);
        } else {
            bad_flow.push_back(el.error());
        }
    }

    return std::make_pair(std::move(bad_flow), std::move(good_flow));
}