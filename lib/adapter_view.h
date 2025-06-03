#pragma once
#include <vector>
#include <string>
#include "concept_range.h"
#include "func_traits.h"

template<typename Range, typename Adapter>
concept Adapters = requires(const Adapter& adapter) {
    typename Adapter::template View<Range>;
    typename Adapter::template iterator<typename std::decay_t<Range>::iterator>;
    
    &Adapter::Do;
};

template<Ranges Range, typename Adapter>
requires Adapters<Range, Adapter>
struct AdapterView {
    using Daughter = typename Adapter::template View<Range>;
    using StoredRange = std::decay_t<Range>;

    using iterator = typename Adapter::template iterator<typename StoredRange::iterator>;
    using value_type = std::decay_t<decltype(*std::declval<iterator>())>;;

    AdapterView(Range range, Adapter&& adapter) 
    : range_(std::move(range)), adapter_(std::forward<Adapter>(adapter)) {} 
    
    auto begin() {
        return static_cast<Daughter*>(this)->begin();
    }
    
    auto end() {
        return static_cast<Daughter*>(this)->end();
    }

    auto begin() const {
        return static_cast<const Daughter*>(this)->begin();
    }
    
    auto end() const {
        return static_cast<const Daughter*>(this)->end();
    }
    
    StoredRange range_;
    Adapter adapter_;
};

template<Ranges Range, typename Adapter>
requires Adapters<Range, Adapter>
auto operator|(Range&& range, Adapter&& adapter) {
    return AdapterView(std::forward<Range>(range), std::forward<Adapter>(adapter));
}