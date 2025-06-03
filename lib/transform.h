#pragma once
#include <functional>
#include "adapter_view.h"
#include "func_traits.h"
#include "concept_range.h"

template<typename Iter, typename Ret, typename Arg>
struct IteratorTransform;

template<Ranges Range, typename Ret, typename Arg>
struct TransformView;

template<typename Ret, typename Arg>
struct Transform {
    std::function<Ret(Arg)> func_;
    
    template<typename Range>
    using View = TransformView<Range, Ret, Arg>;
    
    template<typename Iter>
    using iterator = IteratorTransform<Iter, Ret, Arg>;
        
    template<typename Function>
    Transform(Function func) : func_(std::move(func)) {}
    
    Ret Do(const Arg& value) const {
        return func_(value);
    };
};

template<typename Function>
Transform(Function) -> Transform<typename unary_func_traits<Function>::return_type, 
                                        typename unary_func_traits<Function>::argument_type>;

template<typename Iter, typename Ret, typename Arg>
struct IteratorTransform {
    
    IteratorTransform(Iter it, const Transform<Ret, Arg>& adap) : it_(it), adapter_(adap) {}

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
    
    const Transform<Ret, Arg>& adapter_;
    Iter it_;
};

template<Ranges Range, typename Ret, typename Arg>
struct TransformView : public AdapterView<Range, Transform<Ret, Arg>> {
    using iterator = IteratorTransform<typename Range::iterator, Ret, Arg>;

    iterator begin() {
        return iterator(this->range_.begin(), this->adapter_);
    }

    iterator end() {
        return iterator(this->range_.end(), this->adapter_);
    }

    iterator begin() const {
        return iterator(this->range_.begin(), this->adapter_);
    }

    iterator end() const {
        return iterator(this->range_.end(), this->adapter_);
    }
};