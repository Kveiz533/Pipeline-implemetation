#pragma once


#include <expected>
#include <optional>
#include <utility>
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

template <typename RightRange, typename LeftKeyExtractor, typename RightKeyExtractor>
class JoinWithExtractors {
public:
    JoinWithExtractors(RightRange right_range, LeftKeyExtractor left_extractor, RightKeyExtractor right_extractor)
        : right_range_(std::forward<RightRange>(right_range)),
          left_extractor_(std::forward<LeftKeyExtractor>(left_extractor)),
          right_extractor_(std::forward<RightKeyExtractor>(right_extractor)) {}

    template <typename LeftRange>
    auto operator()(LeftRange&& left_range) const {
        using LeftType = typename std::decay_t<decltype(*left_range.begin())>;
        using RightType = typename std::decay_t<decltype(*right_range_.begin())>;
        
        std::unordered_multimap<decltype(left_extractor_(LeftType{})), RightType> right_map;
        
        for (const auto& elem : right_range_) {
            right_map.emplace(right_extractor_(elem), elem);
        }

        std::vector<JoinResult<LeftType, RightType>> result;
        for (const auto& left_elem : left_range) {
            auto key = left_extractor_(left_elem);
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
    LeftKeyExtractor left_extractor_;
    RightKeyExtractor right_extractor_;
};

template <typename RightRange>
class JoinKV {
public:
    JoinKV(RightRange right_range) : right_range_(std::forward<RightRange>(right_range)) {}

    template <typename LeftRange>
    auto operator()(LeftRange&& left_range) const {
        using LeftType = typename std::decay_t<decltype(*left_range.begin())>;
        using RightType = typename std::decay_t<decltype(*right_range_.begin())>;
        
        std::unordered_multimap<typename LeftType::key_type, typename RightType::value_type> right_map;
        
        for (const auto& elem : right_range_) {
            right_map.emplace(elem.key, elem.value);
        }

        std::vector<JoinResult<typename LeftType::value_type, typename RightType::value_type>> result;
        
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
    return JoinKV<RightRange>(std::forward<RightRange>(right_range));
}

template <typename RightRange, typename LeftKeyExtractor, typename RightKeyExtractor>
auto Join(RightRange&& right_range, LeftKeyExtractor&& left_extractor, RightKeyExtractor&& right_extractor) {
    return JoinWithExtractors<RightRange, LeftKeyExtractor, RightKeyExtractor>(
        std::forward<RightRange>(right_range),
        std::forward<LeftKeyExtractor>(left_extractor),
        std::forward<RightKeyExtractor>(right_extractor)
    );
}

template <typename LeftRange, typename RightRange>
auto operator|(LeftRange&& left_range, JoinKV<RightRange>&& join) {
    return join(std::forward<LeftRange>(left_range));
}

template <typename LeftRange, typename RightRange, typename LKE, typename RKE>
auto operator|(LeftRange&& left_range, JoinWithExtractors<RightRange, LKE, RKE>&& join) {
    return join(std::forward<LeftRange>(left_range));
}
