#pragma once
#include "adapter_view.h"

template<typename Function>
struct Transform;

template<typename Range, typename Function>
struct TransformView;

template<typename Function>
struct Transform {
    Function func_;

    template<typename Iter>
    using View = TransformView<Iter, Function>;

    Transform(Function func) : func_(std::move(func)) {}

    template<typename Arg>
    auto Do(Arg&& value) {
        return func_(std::forward<Arg>(value));
    }

};

template<typename Iter, typename Function>
struct IteratorTransform {
    
    IteratorTransform(Iter it, Transform<Function>& adap) : it_(it), adapter_(adap) {}

    auto operator*() {
        return adapter_.Do(*it_);
    }

    IteratorTransform& operator++() {
        ++it_;
        return *this;
    }

    bool operator!=(IteratorTransform other) const {
        return it_ != other.it_;
    }
    
    Transform<Function>& adapter_;
    Iter it_;
};

template<typename Range, typename Function>
struct TransformView : public AdapterView<Range, Transform<Function>> {
    using iterator = IteratorTransform<Range, Function>;

    iterator begin() {
        return iterator(this->begin_, this->adapter_);
    }

    iterator end() {
        return iterator(this->end_, this->adapter_);
    }
};