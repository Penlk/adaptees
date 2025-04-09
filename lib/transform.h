#pragma once
#include <functional>
#include "adapter_view.h"


template<typename T>
struct unary_func_traits {};

template<typename Class, typename Arg, typename Ret>
struct unary_func_traits<Ret(Class::*)(Arg) const> {
    using return_type = Ret;
    using argument_type = Arg;
};

template<typename Arg, typename Ret>
struct unary_func_traits<Ret(*)(Arg)> {
    using return_type = Ret;
    using argument_type = Arg;
};

template<typename Lambda>
requires(requires(Lambda T) {&Lambda::operator();})
struct unary_func_traits<Lambda> : unary_func_traits<decltype(&Lambda::operator())> {};

template<typename Iter, typename Ret, typename Arg>
struct IteratorTransform;

template<typename Range, typename Ret, typename Arg>
struct TransformView;

template<typename Ret, typename Arg>
struct Transform {
    std::function<Ret(Arg)> func_;
    
    template<typename Range>
    using View = TransformView<Range, Ret, Arg>;
    
    template<typename Iter>
    using const_iterator = IteratorTransform<Iter, Ret, Arg>;
        
    template<typename Function>
    Transform(Function func) : func_(std::move(func)) {}
    
    auto Do(const Arg& value) {
        return func_(value);
    };
};

template<typename Function>
Transform(Function) -> Transform<typename unary_func_traits<Function>::return_type, 
                                        typename unary_func_traits<Function>::argument_type>;

template<typename Iter, typename Ret, typename Arg>
struct IteratorTransform {
    
    IteratorTransform(Iter it, Transform<Ret, Arg>& adap) : it_(it), adapter_(adap) {}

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
    
    Transform<Ret, Arg>& adapter_;
    Iter it_;
};

template<typename Range, typename Ret, typename Arg>
struct TransformView : public AdapterView<Range, Transform<Ret, Arg>> {
    using const_iterator = IteratorTransform<typename Range::const_iterator, Ret, Arg>;

    const_iterator begin() {
        return const_iterator(this->range_.begin(), this->adapter_);
    }

    const_iterator end() {
        return const_iterator(this->range_.end(), this->adapter_);
    }
};