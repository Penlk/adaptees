#pragma once
#include <functional>
#include <map>
#include <list>
#include "adapter_view.h"
#include "func_traits.h"
#include "concept_range.h"

template<typename Accum, typename Key, typename Value>
struct AggregateByKey {
    
    template<typename BFunc, typename UFunc>
    requires std::same_as<typename binary_func_traits<BFunc>::first_argument_type, 
                            typename unary_func_traits<UFunc>::argument_type>
    AggregateByKey(const Accum& val_def, BFunc func_acc, UFunc func_key) : 
    func_accum_(std::move(func_acc)), func_get_key_(std::move(func_key)), value_def_(val_def) {}

    Accum value_def_;
    std::function<void(const Value&, Accum&)> func_accum_;
    std::function<Key(const Value&)> func_get_key_;
};

template<typename Accum, typename BFunc, typename UFunc>
AggregateByKey(const Accum& val_def, BFunc func_acc, UFunc func_key) -> 
AggregateByKey<Accum, typename unary_func_traits<UFunc>::return_type,
                typename unary_func_traits<UFunc>::argument_type>;



template<Ranges Range, typename Accum, typename Key, typename Value>
auto operator|(Range&& range, const AggregateByKey<Accum, Key, Value>& adapter) {
    std::list<std::pair<Key, Accum>> result;
    std::map<Key, Accum*> map;

    for (const Value& value : range) {
        Key key = adapter.func_get_key_(value);

        if (!map.contains(key)) {
            result.push_back({key, adapter.value_def_});
            map[key] = &((*result.rbegin()).second);
        }

        adapter.func_accum_(value, *map[key]);
    }

    return result;
}