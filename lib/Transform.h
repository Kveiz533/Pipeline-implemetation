#pragma once

#include "IteratorRange.h"


template <typename Predicate>
class Transform {
    public:
        template <typename Iter>
        class TransformIterator {
            public:
                TransformIterator(Iter begin, Iter end, Predicate predicate) 
                    : it_begin_(begin), it_end_(end), predicate_(predicate) {}

                auto operator*() { 
                    auto&& value = *it_begin_;
                    return predicate_(value); 
                }

                TransformIterator& operator++() { 
                    ++it_begin_; 
                    return *this;
                }

                bool operator!=(const TransformIterator& other) const {
                    return (it_begin_ != other.it_begin_);
                }

            private:
                Iter it_begin_;
                Iter it_end_;
                Predicate predicate_;
        };

        Transform(Predicate predicate) : predicate_(predicate) {}
        
        auto operator()(auto&& range) {
            using Iter_tp = decltype(range.begin());
            return IteratorRange(
                TransformIterator<Iter_tp>(range.begin(), range.end(), predicate_),
                TransformIterator<Iter_tp>(range.end(), range.end(), predicate_)
            );
        }

    private:
        Predicate predicate_;
};