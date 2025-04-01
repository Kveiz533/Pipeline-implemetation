#pragma once 

#include <expected>
#include <fstream> 
#include <memory>
#include "IteratorRange.h"



class OpenFiles {
    public:
        template <typename It>
        class OpenFilesIterator {
            public:
                OpenFilesIterator(It begin, It end) : it_begin_(begin), it_end_(end) {
                    OpenFile();
                }
                
                std::ifstream& operator*() const {
                    return *current_stream_;
                }
                
                OpenFilesIterator& operator++() {
                    if (current_stream_) {
                        current_stream_->close();
                    }
                    ++it_begin_;
                    if (it_begin_ != it_end_) {
                        OpenFile();
                    }

                    return *this;
                }
                
                bool operator!=(const OpenFilesIterator& other) const {
                    return it_begin_ != other.it_begin_;
                }
                
            private:
            void OpenFile() {
                if (!(it_begin_ != it_end_)) {
                    return;
                }
                current_stream_ = std::make_shared<std::ifstream>((*it_begin_).path());
                if (!current_stream_->is_open()) {
                    current_stream_.reset();
                    ++it_begin_;
                    if (it_begin_ != it_end_) {
                        OpenFile();
                    }
                }
            }
                
                It it_begin_;
                It it_end_;
                std::shared_ptr<std::ifstream> current_stream_;
            };
    
        template <typename Range>
        auto operator()(Range&& range) {
            using Iter = decltype(range.begin());
            return IteratorRange(OpenFilesIterator<Iter>(range.begin(), range.end()), OpenFilesIterator<Iter>(range.end(), range.end()));
        }
};