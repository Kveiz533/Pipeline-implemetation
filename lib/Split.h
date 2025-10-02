#pragma once


#include <expected>
#include <iostream>
#include <string>
#include "IteratorRange.h"


class Split {
    public:
        template <typename Iter>
        class SplitIterator {
        public:
            SplitIterator(Iter file_begin, Iter file_end, const std::string& delimiters)
                : file_it_(file_begin), file_end_(file_end), delimiters_(delimiters), just_initialized(true), current_stream_(nullptr) {}
    
            auto operator*() {
                if (just_initialized) {
                    ResetStream(); 
                    NextWord(); 
                    just_initialized = false;
                }
                return current_word_;
            }
    
            SplitIterator& operator++() {
                NextWord();
                return *this;
            }
    
            bool operator!=(const SplitIterator& other) const {
                return file_it_ != other.file_it_ || file_end_ != other.file_end_ || current_word_ != other.current_word_;
            }
    
        private:
            void ResetStream() {
                if (file_it_ != file_end_) {
                    current_stream_ = dynamic_cast<std::istream*>(&(*file_it_));
                    if (current_stream_) {
                        current_stream_->clear();
                        current_stream_->seekg(0);
                    }
                }
            }
    
            void NextWord() {
                current_word_.clear();
                if (!current_stream_) {
                    NextStream();
                    if (!current_stream_) {
                        return;
                    } 
                }
    
                char letter;
                bool got_letter = false;

                while (true) {
                    if (!current_stream_->get(letter)) {
                        if (got_letter || !current_word_.empty()) return;
                        NextStream();
                        if (!current_stream_) {
                            return;
                        }
                        continue;
                    }
    
                    if (delimiters_.find(letter) != std::string::npos) {
                        return;
                    }
    
                    got_letter = true;
                    current_word_ += letter;
                }
            }
    
            void NextStream() {
                ResetStream();
    
                while (file_it_ != file_end_) {
                    ++file_it_;
    
                    if (!(file_it_ != file_end_)) {
                        current_stream_ = nullptr;
                        return;
                    }
    
                    ResetStream();
                    current_stream_ = dynamic_cast<std::istream*>(&(*file_it_));
    
                    if (current_stream_) {
                        return; 
                    }
                }
                
                current_stream_ = nullptr;
            }

            Iter file_it_;
            Iter file_end_;
            std::string delimiters_;
            std::string current_word_;
            std::istream* current_stream_;
            bool just_initialized;
        };
    
        Split(const std::string& delimiters) : delimiters_(delimiters) {}
    
        template <typename Range>
        auto operator()(Range&& range) {
            using Iter = decltype(range.begin());
            return IteratorRange<SplitIterator<Iter>>(
                SplitIterator<Iter>(range.begin(), range.end(), delimiters_),
                SplitIterator<Iter>(range.end(), range.end(), delimiters_)
            );
        }
    
    private:
        std::string delimiters_;
};