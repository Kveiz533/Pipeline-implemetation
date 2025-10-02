#pragma once

#include <expected>
#include <utility>
#include "IteratorRange.h"

class SplitExpected {
    public:
        template <typename Iter>
        class ExpectedIterator {
        public:
            ExpectedIterator(Iter begin, Iter end)
                : it_begin_(begin), it_end_(end) {}
    
            auto operator*() {
                SkipUnexpected();
                return (*it_begin_).value(); 
            }
    
            ExpectedIterator& operator++() {
                ++it_begin_;
                SkipUnexpected();
                return *this;
            }
    
            bool operator!=(const ExpectedIterator& other) const {
                return it_begin_ != other.it_begin_;
            }
    
        private:
            void SkipUnexpected() {
                while (it_begin_ != it_end_ && !(*it_begin_).has_value()) {
                    ++it_begin_;
                }
            }
    
            Iter it_begin_;
            Iter it_end_;
        };
    
        template <typename Iter>
        class UnexpectedIterator {
        public:
            UnexpectedIterator(Iter begin, Iter end)
                : it_begin_(begin), it_end_(end) {}
    
            auto operator*() {
                SkipExpected();
                return (*it_begin_).error(); 
            }
    
            UnexpectedIterator& operator++() {
                ++it_begin_;
                SkipExpected();
                return *this;
            }
    
            bool operator!=(const UnexpectedIterator& other) const {
                return it_begin_ != other.it_begin_;
            }
    
        private:
            void SkipExpected() {
                while (it_begin_ != it_end_ && (*it_begin_).has_value()) {
                    ++it_begin_;
                }
            }
    
            Iter it_begin_;
            Iter it_end_;
        };
    
        template <typename Range>
        auto operator()(Range&& range) {
            using Iter = decltype(range.begin());
    
            return std::make_pair(
                IteratorRange(
                    UnexpectedIterator<Iter>(range.begin(), range.end()),
                    UnexpectedIterator<Iter>(range.end(), range.end())
                ),
                IteratorRange(
                    ExpectedIterator<Iter>(range.begin(), range.end()),
                    ExpectedIterator<Iter>(range.end(), range.end())
                )
            );
        }
};