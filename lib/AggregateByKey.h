#pragma once

#include <expected>
#include <utility>
#include <unordered_map>
#include <vector>


template <typename DefaultValue, typename Aggregator, typename KeyExtractor>
class AggregateByKey {
public:
    AggregateByKey(DefaultValue initial_value, Aggregator aggregator, KeyExtractor key_extractor)
        : initial_value_(initial_value), aggregator_(aggregator), key_extractor_(key_extractor) {}

    template <typename Range>
    auto operator()(Range&& range) const {
        using KeyType = decltype(key_extractor_(*range.begin()));

        std::unordered_map<KeyType, size_t> index_map;
        std::vector<std::pair<KeyType, DefaultValue>> result;

        for (const auto& elem : range) {
            KeyType key = key_extractor_(elem);
        
            if (index_map.find(key) == index_map.end()) {
                index_map[key] = result.size();
                result.emplace_back(key, initial_value_);
            }
            
            aggregator_(elem, result[index_map[key]].second);
        }

        return result;
    }

private:
    DefaultValue initial_value_;
    Aggregator aggregator_;
    KeyExtractor key_extractor_;
};