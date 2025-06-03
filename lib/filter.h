#pragma once

#include <functional>
#include "adapter_view.h"
#include "func_traits.h"
#include "concept_range.h"

template<typename Iter, typename Arg>
struct FilterIterator;

template<Ranges Range, typename Arg>
struct FilterView;

template<typename Arg>
struct Filter {

    template<typename Iter>
    using View = FilterView<Iter, Arg>;

    template<typename Iter>
    using iterator = FilterIterator<Iter, Arg>;

    template<typename Function>
    Filter(Function&& func) : checker_(std::forward<Function>(func)) {}
    
    bool Do(Arg value) const {
        return checker_(value);
    }

    std::function<bool(Arg)> checker_;
};

template<typename Function>
Filter(Function&& func) -> Filter<typename unary_func_traits<Function>::argument_type>;

template<typename Iter, typename Arg>
struct FilterIterator {
    FilterIterator(Iter iter, Iter iter_end, const Filter<Arg>& adapter) 
        : adapter_(adapter), iter_(iter), iter_end_(iter_end) {
        
        for (; iter_ != iter_end_ && !adapter_.Do(*iter_); ++iter_) {}
        
    }

    auto operator*() {
        return *iter_;
    }

    FilterIterator& operator++() {
        ++iter_;
        for (; iter_ != iter_end_ && !adapter_.Do(*iter_); ++iter_) {}

        return *this;
    }

    bool operator!=(const FilterIterator& other) const { return iter_ != other.iter_; }

    Iter iter_;
    Iter iter_end_;
    const Filter<Arg>& adapter_;
};

template<Ranges Range, typename Arg>
struct FilterView : public AdapterView<Range, Filter<Arg>> {

    using iterator = FilterIterator<typename Range::iterator, Arg>;

    auto begin() {
        return FilterIterator(this->range_.begin(), this->range_.end(), this->adapter_);
    }

    auto end() {
        return FilterIterator(this->range_.end(), this->range_.end(), this->adapter_);
    }

    auto begin() const {
        return FilterIterator(this->range_.begin(), this->range_.end(), this->adapter_);
    }

    auto end() const {
        return FilterIterator(this->range_.end(), this->range_.end(), this->adapter_);
    }
};
