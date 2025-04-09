#include <vector>
#include <iterator>
#include <type_traits>

struct AsVector {};
#include<iostream>
template<typename Range>
auto operator|(Range&& range, AsVector) {    
    using result_type = std::decay_t<decltype(*std::begin(range))>;
    
    std::vector<result_type> result;

    for (auto it_ = range.begin(); it_ != range.end(); ++it_) {
        auto asd = *it_;
        result.push_back(*it_);
    }
    
    // for (auto&& item : range) {
    //     result.push_back(item);
    // }

    return result;
}