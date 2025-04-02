#pragma once 

#include <expected>
#include <iostream>


class Out {
    public:
        Out(std::ostream& os) : os_(os) {}

        template <typename Range>
        auto operator()(Range&& range) {
            for (auto elem: range) {
                os_ << elem;
            }

            return range;
        }
        
    private:
        std::ostream& os_;
};