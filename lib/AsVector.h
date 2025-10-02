#pragma once

#include <expected>
#include <vector>


class AsVector {
public:
	AsVector() = default;

	template <typename Range>
	auto operator()(Range&& range) {
		using ValueType = std::decay_t<decltype(*range.begin())>;
		std::vector<ValueType> result;

		for (auto&& elem : range) {
			result.push_back(elem);
		}

		return result;
	}
};