#pragma once
#include <ranges>
#include <optional>
#include "adapter_view.h"
#include "transform.h"
#include "as_vector.h"
#include "filter.h"
#include "split.h"
#include "as_data_flow.h"
#include "write.h"
#include "drop_nullopt.h"
#include "split_expected.h"
#include "aggregate_by_key.h"

// template <typename Key, typename Value>
// struct KV {
// 	Key key;
// 	Value value;
// };

// template <typename Base, typename Joined>
// struct JoinResult {
// 	Base base;
// 	std::optional<Joined> joined;
// };

// template<typename Adapter>
// struct Dir {
// 	Adapter left_adapter_;
// };

// template<typename Adapter>
// struct OpenFiles {
// 	Adapter left_adapter_;
// };

// template<typename Adapter>
// struct Out {
// 	Adapter left_adapter_;
// };

// template<typename Container>
// Container& AsDataFlow(Container&& container) {
// 	return container;
// };

// template<typename Adapter>
// struct Write {
// 	Adapter left_adapter_;
// };

// template<typename Adapter>
// struct Join {
// 	Adapter left_adapter_;
// };

// template<typename Adapter>
// struct DropNullopt {
// 	Adapter left_adapter_;
// };

// template<typename Adapter>
// struct SplitExpected {
// 	Adapter left_adapter_;
// };

// template<typename Adapter>
// struct AggregateByKey {
// 	Adapter left_adapter_;
// };
