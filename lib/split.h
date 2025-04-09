#pragma once
#include <string>
#include <sstream>
#include <vector>
#include "adapter_view.h"

template<typename Range>
struct SplitView;

struct Split {
    
    template<typename Iter>
    using View = SplitView<Iter>;

    Split(std::string delim) : delimeters(std::move(delim)) {}
    
    bool Do(char symbol) const {
        return delimeters.find(symbol) == std::string::npos;
    }

    std::string delimeters;
};

template<typename Iter>
struct IteratorSplit {
    
    IteratorSplit(Iter it, Iter end, const Split& adap) : it_(it), end_(end), adapter_(adap), counter_(0) {
        if (it != end) {
            token_ = it->str();
        }
    }

    std::string operator*() { 
        return result_;
    }

    IteratorSplit& operator++() {
        char c;
        result_.clear();

        while (it_ != end_) {
            if (counter_ >= token_.size()) {
                if (result_.empty()) {
                    ++it_;
                    if (it_ != end_) {
                        token_ = it_->str();
                    }
                    counter_ = 0;
                    continue;
                } else {
                    return *this;
                }
            }

            c = token_[counter_];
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
    std::string token_;
    size_t counter_;
};

template<typename Range>
struct SplitView : public AdapterView<Range, Split> {
    using iterator = IteratorSplit<Range>;

    iterator begin() const {
        return ++iterator(this->begin_, this->end_, this->adapter_);
    }

    iterator end() const {
        return iterator(this->end_, this->end_, this->adapter_);
    }
};