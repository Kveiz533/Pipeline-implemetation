#pragma once

#include <expected>
#include <optional>
#include <unordered_map>
#include <vector>


template <typename Key, typename Value>
struct KV {
    Key key;
    Value value;

    using key_type = Key;
    using value_type  = Value;

    bool operator==(const KV& other) const = default;
};

template <typename Base, typename Joined>
struct JoinResult {
    Base base;
    std::optional<Joined> joined;

    bool operator==(const JoinResult& other) const = default;
};

template <typename RightRange, typename LeftKeyExtr, typename RightKeyExtr>
class JoinWithExtractors {
public:
    JoinWithExtractors(RightRange right_range, LeftKeyExtr left_key_extr, RightKeyExtr right_key_extr)
        : right_range_(right_range),
        left_key_extr_(left_key_extr),
        right_key_extr_(right_key_extr) {}

    template <typename LeftRange>
    auto operator()(LeftRange&& left_range) const {
        using LeftType = typename std::decay_t<decltype(*left_range.begin())>;
        using RightType = typename std::decay_t<decltype(*right_range_.begin())>;
        
        std::unordered_multimap<decltype(left_key_extr_(LeftType{})), RightType> right_map;
        std::vector<JoinResult<LeftType, RightType>> result;
        
        for (const auto& elem : right_range_) {
            right_map.emplace(right_key_extr_(elem), elem);
        }

        for (const auto& left_elem : left_range) {
            auto key = left_key_extr_(left_elem);
            auto [begin, end] = right_map.equal_range(key);
            if (begin == end) {
                result.emplace_back(left_elem, std::nullopt);
            } else {
                for (auto it = begin; it != end; ++it) {
                    result.emplace_back(left_elem, it->second);
                }
            }
        }
        return result;
    }

private:
    RightRange right_range_;
    LeftKeyExtr left_key_extr_;
    RightKeyExtr right_key_extr_;
};

template <typename RightRange>
class JoinWithoutExtractors {
public:
    JoinWithoutExtractors(RightRange right_range) : right_range_(right_range) {}

    template <typename LeftRange>
    auto operator()(LeftRange&& left_range) const {
        using LeftType = std::decay_t<decltype(*left_range.begin())>;
        using RightType = std::decay_t<decltype(*right_range_.begin())>;
        
        std::unordered_multimap<typename LeftType::key_type, typename RightType::value_type> right_map;
        std::vector<JoinResult<typename LeftType::value_type, typename RightType::value_type>> result;
        
        for (const auto& elem : right_range_) {
            right_map.emplace(elem.key, elem.value);
        }
        
        for (const auto& left_elem : left_range) {
            auto [begin, end] = right_map.equal_range(left_elem.key);
            if (begin == end) {
                result.emplace_back(left_elem.value, std::nullopt);
            } else {
                for (auto it = begin; it != end; ++it) {
                    result.emplace_back(left_elem.value, it->second);
                }
            }
        }
        return result;
    }

private:
    RightRange right_range_;
};

template <typename RightRange>
auto Join(RightRange&& right_range) {
    return JoinWithoutExtractors<RightRange>(right_range);
}

template <typename RightRange, typename LeftKeyExtr, typename RightKeyExtr>
auto Join(RightRange&& right_range, LeftKeyExtr&& left_key_extr, RightKeyExtr&& right_key_extr) {
    return JoinWithExtractors<RightRange, LeftKeyExtr, RightKeyExtr>(right_range, left_key_extr, right_key_extr);
}

template <typename LeftRange, typename RightRange>
auto operator|(LeftRange&& left_range, JoinWithoutExtractors<RightRange>&& join) {
    return join(left_range);
}

template <typename LeftRange, typename RightRange, typename LeftKeyExtr, typename RightKeyExtr>
auto operator|(LeftRange&& left_range, JoinWithExtractors<RightRange, LeftKeyExtr, RightKeyExtr>&& join) {
    return join(left_range);
}
