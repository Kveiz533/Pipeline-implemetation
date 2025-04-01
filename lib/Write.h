#pragma once


#include <expected>
#include <iostream>
#include <utility>


class Write {
    public:
        Write(std::ostream& os, char delimiter)
            : os_(os), delimiter_(delimiter) {}
    
        template <typename Range>
        auto operator()(Range&& range) const {
            for (const auto& elem : range) {
                os_ << elem << delimiter_;
            }
            return std::forward<Range>(range);
        }
    
    private:
        std::ostream& os_;
        char delimiter_;
};
