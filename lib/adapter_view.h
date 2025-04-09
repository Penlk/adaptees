#pragma once
#include <vector>
#include <string>

template<typename T>
concept GettableString = requires(T obj) {
    obj >> std::string();
};

template<typename T>
concept View = requires(const T view) {
    typename std::remove_reference_t<T>::const_iterator;
    // view.begin();
    // view.end();
    {view.begin()} -> std::same_as<typename std::remove_reference_t<T>::const_iterator>;
    {view.end()} -> std::same_as<typename std::remove_reference_t<T>::const_iterator>;
};

template<typename T>
concept ReqRange = requires(T obj) {
    
    typename T::template View<typename std::vector<int>::iterator>;

    // requires View<typename T::template View<typename std::vector<int>::iterator>>;
};

template<typename Range, ReqRange Adapter>
struct AdapterView {
    using Daughter = typename Adapter::template View<Range>;
    using StoredRange = std::decay_t<Range>;

    
    AdapterView(Range begin, Range end, Adapter&& adapter) 
    : begin_(begin), end_(end), adapter_(std::forward<Adapter>(adapter)) {} 
    
    auto begin() {
        return static_cast<Daughter*>(this)->begin();
    }
    
    auto end() {
        return static_cast<Daughter*>(this)->end();
    }
    
    const StoredRange range_;
    Adapter adapter_;
};

template<typename Range, ReqRange Adapter>
auto operator|(Range&& range, Adapter&& adapter) {
    return AdapterView(range.begin(), range.end(), std::forward<Adapter>(adapter));
}