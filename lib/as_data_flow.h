#pragma once
#include "adapter_view.h"
#include "concept_range.h"

template<Ranges Container, bool Flow>
struct AsDataFlow;

template<Ranges Container>
struct AsDataFlow<Container, false> {
	using value_type = typename Container::value_type;
	using iterator = typename Container::const_iterator;

	AsDataFlow(const Container& container) : container_(&container) {}

	iterator begin() const {
		return (*container_).begin();
	}

	iterator end() const {
		return (*container_).end();
	}

	const Container* container_;
};

template<typename T>
struct IsFlow : std::false_type {};

template<typename T>
concept ConceptIsFlow = requires(T val) {val >> char();}; 

template<ConceptIsFlow T>
struct IsFlow<T> : std::true_type {};

template<typename T>
concept RangeWithFlow = requires(T range) {
	requires Ranges<T>;
	
	IsFlow<std::decay_t<decltype(*range.begin())>>::value;
};


template<RangeWithFlow Container>
struct AsDataFlow<Container, true> {
	using value_type = typename Container::value_type;
	using iterator = typename Container::iterator;

	AsDataFlow(Container& container) : container_(&container) {}

	iterator begin() const {
		return (*container_).begin();
	}

	iterator end() const {
		return (*container_).end();
	}

	Container* container_;
};


template<typename Container>
AsDataFlow(const Container&) -> AsDataFlow<Container, false>;

template<RangeWithFlow Container>
AsDataFlow(Container&) -> AsDataFlow<Container, true>;