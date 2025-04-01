// #pragma once

// #include "IteratorRange.h"
// #include <algorithm>
// #include <vector>


// template<typename Predicate>
// class Transform {
// public:
//     Transform(Predicate transformer) : transformer_(transformer) {}

//     auto operator()(auto&& pipeline) {
//         using IteratorType = decltype(pipeline.begin());
//         return IteratorRange(
//             TransformIterator<IteratorType>(pipeline.begin(), pipeline.end(), transformer_),
//             TransformIterator<IteratorType>(pipeline.end(), pipeline.end(), transformer_)
//         );
//     }

// private:
//     Predicate transformer_;

//     template<typename Iterator>
//     class TransformIterator {
//     public:
//         TransformIterator(Iterator begin, Iterator end, Predicate pred) 
//                 : current_(std::move(begin))
//                 , end_(std::move(end))
//                 , predicate_(std::move(pred)) {}

//         TransformIterator& operator++() {
//             ++current_;
//             return *this;
//         }

//         auto operator*() {
//             auto&& value = *current_;
//             return predicate_(value);
//         }

//         bool operator==(const TransformIterator& other) const {
//             return current_ == other.current_;
//         }

//         bool operator!=(const TransformIterator& other) const {
//             return current_ != other.current_;
//         } 

//     private:
//         Iterator current_;
//         Iterator end_;
//         Predicate predicate_;
//     };
// };


#include <vector>
template<typename Value, typename Aggregator, typename KeySelect> 
class AggregateByKey {
public:
    AggregateByKey(Value value, Aggregator aggregator, KeySelect key)
            : value_(std::move(value))
            , aggregator_(std::move(aggregator))
            , key_(std::move(key)) {}

    auto operator()(auto&& pipeline) {
        using KeyType = decltype(key_(*pipeline.begin()));
        std::vector<std::pair<KeyType, Value>> result_vec;

        for (const auto& element : pipeline) {
            auto current_key = key_(element);
            auto it = std::ranges::find_if(result_vec.begin(), result_vec.end(),
                [&current_key](const auto& pair) { return pair.first == current_key; });
            
            if (it == result_vec.end()) {
                result_vec.emplace_back(current_key, value_);
                it = result_vec.end() - 1;
            }
            aggregator_(element, it->second);   
        }
        
        return result_vec;
    }

private:
    Value value_;
    Aggregator aggregator_;
    KeySelect key_;

};