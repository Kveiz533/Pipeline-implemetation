#pragma once

#include "IteratorRange.h"


template <typename Predicate> 
class Filter {
public:
    template <typename Iter>
    class FilterIterator {
    public:
        FilterIterator(Iter begin, Iter end, Predicate predicate) 
            : it_begin_(begin), it_end_(end), predicate_(predicate) {
            SkipNonMatchingFiles();
        }
        
        auto operator*() { 
            return *it_begin_; 
        }

        FilterIterator& operator++() { 
            ++it_begin_; 
            SkipNonMatchingFiles();
            return *this;
        }

        bool operator!=(const FilterIterator& other) const {
            return it_begin_ != other.it_begin_;
        }
        
    private:
        void SkipNonMatchingFiles() {
            while (it_begin_ != it_end_ && !predicate_(*it_begin_)) {
                ++it_begin_;
            }
        }
        
        Iter it_begin_;
        Iter it_end_;
        Predicate predicate_;
    };

    Filter(Predicate predicate) : predicate_(predicate) {};

    auto operator()(auto&& range) {
        using Iter_tp = decltype(range.begin());
        auto begin = FilterIterator<Iter_tp>(range.begin(), range.end(), predicate_);
        auto end = FilterIterator<Iter_tp>(range.end(), range.end(), predicate_);

        if (begin != end) {
            return IteratorRange(begin, end);
        }
        return IteratorRange(end, end);
    }

private:
    Predicate predicate_;
};