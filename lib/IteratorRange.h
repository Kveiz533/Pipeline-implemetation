#pragma once


template <typename Iter>
class IteratorRange {
public:
    IteratorRange(Iter begin, Iter end) : it_begin_(begin), it_end_(end) {}
    
    Iter begin() const {
        return it_begin_;
    }
    
    Iter end() const { 
        return it_end_;
    }
    
private:
    Iter it_begin_;
    Iter it_end_;
};