#pragma once

template<typename Range, typename Adapter>
struct AdapterView {
    using StoredRange = std::decay_t<Range>;
    using StoredAdapter = std::decay_t<Adapter>;

    StoredAdapter adapter_;
    StoredRange& range_;

    AdapterView(Range& range, Adapter&& adapter) 
        : range_(range), adapter_(std::forward<Adapter>(adapter)) {} 

    auto begin() {
        return Iterator(std::begin(range_), adapter_);
    }

    auto end() {
        return Iterator(std::end(range_), adapter_);
    }

    template<typename Iter>
    struct Iterator {
        Iter iter_;
        Adapter& ref_adapter_;
    
        Iterator(Iter iter, Adapter& adapter) 
            : ref_adapter_(adapter), iter_(iter) {}

        auto operator*() { return ref_adapter_.Do(*iter_); }

        Iterator& operator++() { ++iter_; return *this; }

        bool operator!=(const Iterator& other) const { return iter_ != other.iter_; }

    };
};

template<typename Range, typename Adapter>
requires requires(Range range) {std::begin(range);}
AdapterView<Range, Adapter> operator|(Range&& range, Adapter&& adapter) {
    return AdapterView<Range, Adapter>(std::forward<Range>(range), std::forward<Adapter>(adapter));
}