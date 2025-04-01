#pragma once


template <typename It>
class IteratorRange {
    public:
        IteratorRange(It begin, It end) : it_begin_(begin), it_end_(end) {}
        
        It begin() const {
            return it_begin_;
        }
        
        It end() const { 
            return it_end_;
        }
        
    private:
        It it_begin_;
        It it_end_;
};