#pragma once

template<typename T>
concept Ranges = requires(T range) {
    typename std::decay_t<T>::iterator;
    typename std::decay_t<T>::value_type;

    ++range.begin();
    range.end();
};