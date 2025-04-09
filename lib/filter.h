#pragma once
#include "adapter_view.h"

template<typename Iter, typename Function>
struct FilterIterator;

template<typename Range, typename Function>
struct FilterView;

template<typename Function>
struct Filter {

    template<typename Iter>
    using View = FilterView<Iter, Function>;

    template<typename Iter>
    using const_iterator = FilterIterator<Iter, Function>;

    Function func_;

    Filter(Function&& func) : func_(std::forward<Function>(func)) {}

    template<typename Arg>
    bool Do(Arg&& value) {
        return func_(value);
    }
};

template<typename Iter, typename Function>
struct FilterIterator {
    Iter iter_;
    Iter iter_end_;
    Filter<Function>& adapter_;

    FilterIterator(Iter iter, Iter iter_end, Filter<Function>& adapter) 
        : adapter_(adapter), iter_(iter), iter_end_(iter_end) {}

    auto operator*() {
        return *iter_;
    }

    FilterIterator& operator++() {
        ++iter_;
        for (; iter_ != iter_end_ && !adapter_.Do(*iter_); ++iter_) {}

        return *this;
    }

    bool operator!=(const FilterIterator& other) const { return iter_ != other.iter_; }

};

template<typename Range, typename Function>
struct FilterView : public AdapterView<Range, Filter<Function>> {

    using const_iterator = FilterIterator<typename Range::const_iterator, Function>;

    auto begin() {
        auto it = this->range_.begin();
        for (; it != this->range_.end() && !this->adapter_.Do(*it); ++it) {}
        
        return FilterIterator(it, this->range_.end(), this->adapter_);
    }

    auto end() {
        return FilterIterator(this->range_.end(), this->range_.end(), this->adapter_);
    }
};
