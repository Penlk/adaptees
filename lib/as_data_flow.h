#pragma once
#include "adapter_view.h"

// template<typename Container>
// struct AsDataFlowIterator {
// 	using iter = typename Container::const_iterator;
// 	using value_type = typename Container::value_type;

// 	AsDataFlowIterator(iter it) : it_(it) {}

// 	value_type operator*() {
// 		return *it_;
// 	}

// 	AsDataFlowIterator& operator++() {
// 		++it_;
// 		return *this;
// 	}

// 	bool operator!=(const AsDataFlowIterator& other) const {
// 		return it_ != other.it_;
// 	}

// 	iter it_;
// };

template<typename Container>
struct AsDataFlow {
	using value_type = typename Container::value_type;
	using const_iterator = typename Container::const_iterator;

	AsDataFlow(const Container& container) : container_(&container) {}

	const_iterator begin() const {
		return (*container_).begin();
	}

	const_iterator end() const {
		return (*container_).end();
	}

	const Container* container_;
};

