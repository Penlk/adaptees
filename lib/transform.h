#pragma once

template<typename Function>
struct Transform {
    Function func_;

    Transform(Function&& func) : func_(std::forward<Function>(func)) {}

    template<typename Arg>
    auto Do(Arg&& value) {
        return func_(std::forward<Arg>(value));
    }
};