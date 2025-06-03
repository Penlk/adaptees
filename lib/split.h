#pragma once
#include <string>
#include <sstream>
#include <vector>
#include "adapter_view.h"
#include "concept_range.h"

template<Ranges Range>
struct SplitView;


template<typename T>
concept GettableChar = requires(T it, char symbol) {(*it).get(symbol);};

template<GettableChar Iter>
struct IteratorSplit;

struct Split {
    
    template<typename Range>
    using View = SplitView<Range>;

    template<GettableChar Iter>
    using iterator = IteratorSplit<Iter>;

    Split(std::string delim) : delimeters(std::move(delim)) {}
    
    bool Do(char symbol) const {
        return delimeters.find(symbol) == std::string::npos;
    }

    std::string delimeters;
};

template<GettableChar Iter>
struct IteratorSplit {
    
    IteratorSplit(Iter it, Iter end, const Split& adap) : it_(it), end_(end), adapter_(adap), counter_(0) {}

    std::string& operator*() { 
        return result_;
    }

    IteratorSplit& operator++() {
        char c;
        result_.clear();

        while (it_ != end_) {
            if (!((*it_).get(c))) {
                if (result_.empty()) {
                    ++it_;
                    counter_ = 0;
                    continue;
                } else {
                    return *this;
                }
            }

            ++counter_;

            if (adapter_.Do(c)) {
                result_ += c;
            } else {
                return *this;
            }
        }

        return *this;
    }

    bool operator!=(const IteratorSplit& other) const {
        return it_ != other.it_ || counter_ != other.counter_;
    }
    
    const Split& adapter_;
    Iter it_;
    Iter end_;
    std::string result_;
    size_t counter_;
};

template<Ranges Range>
struct SplitView : public AdapterView<Range, Split> {
    using iterator = IteratorSplit<typename Range::iterator>;

    iterator begin() {
        return ++iterator(this->range_.begin(), this->range_.end(), this->adapter_);
    }

    iterator end() {
        return iterator(this->range_.end(), this->range_.end(), this->adapter_);
    }

    iterator begin() const {
        return ++iterator(this->range_.begin(), this->range_.end(), this->adapter_);
    }

    iterator end() const {
        return iterator(this->range_.end(), this->range_.end(), this->adapter_);
    }
};