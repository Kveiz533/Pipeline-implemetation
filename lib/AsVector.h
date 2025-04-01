#pragma once

#include <expected>
#include <utility>
#include <vector>


class AsVector {
	public:
		AsVector() = default;
	
		template <typename Range>
		auto operator()(Range&& range) {
			using ValueType = std::decay_t<decltype(*range.begin())>;
			std::vector<ValueType> result;
	
			for (auto&& elem : range) {
				result.push_back(std::forward<decltype(elem)>(elem));
			}
	
			return result;
		}
};