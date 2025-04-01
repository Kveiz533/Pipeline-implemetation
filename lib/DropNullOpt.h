#pragma once

#include <expected>
#include <optional>
#include "IteratorRange.h"


class DropNullopt {
	public:
		template <typename Iter>
		class DropNulloptIterator {
			public :
				DropNulloptIterator(Iter begin, Iter end) : it_begin_(begin), it_end_(end) {
                    SkipNullOpt();
                }

				auto operator*() const { 
                    return *it_begin_; 
                }

                DropNulloptIterator& operator++() { 
                    ++it_begin_; 
                    SkipNullOpt();
                    return *this;
                }

				bool operator!=(const DropNulloptIterator& other) {
					return it_begin_ != other.it_begin_;
				}

			private:
				void SkipNullOpt() {
					while (it_begin_ != it_end_ && *it_begin_ == std::nullopt) {
						++it_begin_;
					}
				}

				Iter it_begin_;
				Iter it_end_;
		};
			
		template <typename Range>
		auto operator()(Range&& range) {
			using Iter_tp = decltype(range.begin());
            return IteratorRange(
                DropNulloptIterator<Iter_tp>(range.begin(), range.end()),
                DropNulloptIterator<Iter_tp>(range.end(), range.end())
            );
		}
};