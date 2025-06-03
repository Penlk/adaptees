#pragma once
#include <map>
#include <set>
#include <list>
#include <functional>
#include "transform.h"
#include "concept_range.h"

template <typename Key, typename Value>
struct KV {
	Key key;
	Value value;
};

template <typename Base, typename Joined>
struct JoinResult {
	Base base;
	std::optional<Joined> joined;

    bool operator==(const JoinResult&) const = default;
};

template<typename T>
struct IsKV : std::false_type {};

template<typename K, typename V>
struct IsKV<KV<K, V>> : std::true_type {
    using K_ = K;
    using V_ = V;
};

template<typename Range>
concept RangeWithKV = requires(Range range) {
    requires Ranges<Range>;

    IsKV<std::decay_t<decltype(*range.begin())>>::value ;
};

template<typename KV>
requires requires {IsKV<std::decay_t<KV>>::value;}
struct GetKVID {
    auto operator()(const KV& value) const {
        return value.key;
    }
};

template<Ranges Range, typename Left, typename ID>
struct Join {
    Range range_;

    using RightValue = std::decay_t<decltype(*range_.begin())>;
    using LeftValue = Left;

    template<RangeWithKV TrueRange>
    Join(TrueRange range) : range_(std::move(range)), get_left_id_(GetKVID<Left>()),
                            get_right_id_(GetKVID<RightValue>()) {}
    
    template<typename UFuncLeft, typename UFuncRight>
    Join(Range range, UFuncLeft left_id, UFuncRight right_id) 
    : range_(std::move(range)), get_left_id_(std::move(left_id)), get_right_id_(std::move(right_id)) {}

    std::function<ID(const Left&)> get_left_id_;
    std::function<ID(const RightValue&)> get_right_id_;
};

template<RangeWithKV TrueRange>
Join(TrueRange range) -> 
Join<TrueRange, std::decay_t<decltype(*range.begin())>, 
typename IsKV<std::decay_t<decltype(*range.begin())>>::K_>;


template<Ranges Range, typename UFuncLeft, typename UFuncRight>
Join(Range range, UFuncLeft left_id, UFuncRight right_id) -> 
Join<Range, std::decay_t<typename unary_func_traits<UFuncLeft>::argument_type>, 
typename unary_func_traits<UFuncLeft>::return_type>;


template<RangeWithKV RangeLeft, RangeWithKV RangeRight, typename LeftValue, typename ID>

requires requires(RangeLeft rangel, RangeRight ranger) {
std::same_as<typename IsKV<std::decay_t<decltype(*rangel.begin())>>::K_, 
typename IsKV<std::decay_t<decltype(*ranger.begin())>>::K_>;}

auto operator|(RangeLeft&& range_left, const Join<RangeRight, LeftValue, ID>& adapter) {
    using LValueKV = std::decay_t<decltype(*range_left.begin())>;
    using RValueKV = std::decay_t<decltype(*adapter.range_.begin())>;

    using LValue = typename IsKV<LValueKV>::V_;
    using RValue = typename IsKV<RValueKV>::V_;
    

    std::vector<JoinResult<LValue, RValue>> result;

    for (const LValueKV& l_value : range_left) {
        bool match = false;
        for (const RValueKV& r_value : adapter.range_) {
            if (l_value.key == r_value.key) {
                match = true;
                result.push_back(JoinResult<LValue, RValue>{l_value.value, r_value.value});
            }
        }

        if (!match) {
            result.push_back(JoinResult<LValue, RValue>{l_value.value, std::nullopt});
        }
    }

    
    // std::map<ID, std::map<LValue, std::set<RValue>>> map;

    // for (const LValueKV& l_value : range_left) {
    //     if (!map.contains(l_value.key)) {
    //         map[l_value.key];
    //     }
    //     map[l_value.key][l_value.value];
    // }

    // for (const RValueKV& r_value : adapter.range_) {
    //     if (map.contains(r_value.key)) {
    //         for (auto& el : map[r_value.key]) {
    //             el.second.insert(r_value.value);
    //         }
    //     }
    // }

    // for (auto& id_map : map) {
    //     for (auto& val : id_map.second) {
    //         if (!val.second.size()) {
    //             result.push_back(JoinResult<LValue, RValue>{val.first, std::nullopt});
    //         } else {
    //             for (auto& r : val.second) {
    //                 result.push_back(JoinResult<LValue, RValue>{val.first, r});
    //             }
    //         }
    //     }
    // }


    return result;
}

template<typename RangeLeft, typename RangeRight, typename LeftValue, typename ID>
auto operator|(RangeLeft&& range_left, const Join<RangeRight, LeftValue, ID>& adapter) {
    using LValue = LeftValue;
    using RValue = typename Join<RangeRight, LeftValue, ID>::RightValue;

    std::vector<JoinResult<LValue, RValue>> result;

    for (const LValue& l_value : range_left) {
        ID key_left = adapter.get_left_id_(l_value);
        bool match = false;
        for (const RValue& r_value : adapter.range_) {
            ID key_right = adapter.get_right_id_(r_value);
            if (key_left == key_right) {
                match = true;
                result.push_back(JoinResult<LValue, RValue>{l_value, r_value});
            }
        }

        if (!match) {
            result.push_back(JoinResult<LValue, RValue>{l_value, std::nullopt});
        }
    }

    return result;
}

template<typename T>
struct IsPair : std::false_type {};

template<typename K, typename V>
struct IsPair<std::pair<K, V>> : std::true_type {
    using K_ = K;
    using V_ = V;
};

template<typename Range>
concept RangeWithPair = requires(Range range) {
    requires Ranges<Range>;

    IsPair<std::decay_t<decltype(*range.begin())>>::value;
};

template<RangeWithPair RangeLeft, RangeWithKV RangeRight, typename LeftValue, typename ID>
auto operator|(RangeLeft&& range_left, const Join<RangeRight, LeftValue, ID>& adapter) {
    using LValueKV = std::decay_t<decltype(*range_left.begin())>;
    using RValueKV = std::decay_t<decltype(*adapter.range_.begin())>;

    using LValue = typename IsPair<LValueKV>::V_;
    using RValue = typename IsKV<RValueKV>::V_;
    

    std::vector<JoinResult<LValue, RValue>> result;

    for (const LValueKV& l_value : range_left) {
        bool match = false;
        for (const RValueKV& r_value : adapter.range_) {
            if (l_value.first == r_value.key) {
                match = true;
                result.push_back(JoinResult<LValue, RValue>{l_value.second, r_value.value});
            }
        }

        if (!match) {
            result.push_back(JoinResult<LValue, RValue>{l_value.second, std::nullopt});
        }
    }

    return result;
}
