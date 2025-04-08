struct AsVector {};

#include <vector>
#include <iterator>
#include <type_traits>

template<typename Range>
auto operator|(Range&& range, AsVector) 
    -> std::vector<std::decay_t<decltype(*std::begin(range))>> {
    
    using result_type = std::decay_t<decltype(*std::begin(range))>;
    std::vector<result_type> result;

    for (auto&& item : range) {
        result.push_back(item);
    }

    return result;
}