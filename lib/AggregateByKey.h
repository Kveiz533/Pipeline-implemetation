#pragma once

#include <expected>
#include <utility>
#include <unordered_map>
#include <vector>


template <typename DefaultValue, typename Aggregator, typename KeyExtr>
class AggregateByKey {
public:
    AggregateByKey(DefaultValue initial_value, Aggregator aggregator, KeyExtr key_extr)
        : initial_value_(initial_value),
         aggregator_(aggregator),
         key_extr_(key_extr) {}

    template <typename Range>
    auto operator()(Range&& range) const {
        using KeyType = decltype(key_extr_(*range.begin()));

        std::unordered_map<KeyType, size_t> index_map;
        std::vector<std::pair<KeyType, DefaultValue>> result;

        for (const auto& elem : range) {
            KeyType key = key_extr_(elem);
        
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
    KeyExtr key_extr_;
};