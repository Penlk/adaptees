#pragma once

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


template<typename T>
struct binary_func_traits {};

template<typename Class, typename Left, typename Right, typename Ret>
struct binary_func_traits<Ret(Class::*)(Left, Right) const> {
    using return_type = Ret;
    using first_argument_type = Left;
    using second_argument_type = Right;
};

template<typename Left, typename Right, typename Ret>
struct binary_func_traits<Ret(*)(Left, Right)> {
    using return_type = Ret;
    using first_argument_type = Left;
    using second_argument_type = Right;
};

template<typename Lambda>
requires(requires(Lambda T) {&Lambda::operator();})
struct binary_func_traits<Lambda> : binary_func_traits<decltype(&Lambda::operator())> {};
