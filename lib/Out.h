#pragma once 

#include <expected>
#include <iostream>
#include <utility>


class Out {
    public:
        Out(std::ostream& os) : os_(os) {}

        template <typename Range>
        auto operator()(Range&& range) const {
            for (auto elem: range) {
                os_ << elem;
            }

            return std::forward<Range>(range);
        }
        
    private:
        std::ostream& os_;
};