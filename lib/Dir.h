#pragma once

#include <expected>
#include <filesystem>
#include <variant>
#include <filesystem>



class Dir {
    public:
        class DirIterator {
            public:
                DirIterator(auto it) : it_(it) {}
                
                auto operator*() const {
                    return std::visit([](auto&& it) -> auto { return *it; }, it_);
                }
                
                DirIterator& operator++() {
                    std::visit([](auto&& it) { ++it; }, it_);
                    return *this;
                }
                
                bool operator!=(const DirIterator& other) const {
                    return it_ != other.it_;
                }
                
            private:
                std::variant<std::filesystem::directory_iterator, std::filesystem::recursive_directory_iterator> it_{};
        };

        Dir(const char* path, bool recursive = false) 
        : recursive_(recursive) {
            if (recursive) {
                it_.emplace<1>(std::filesystem::recursive_directory_iterator(path));
            } else {
                it_.emplace<0>(std::filesystem::directory_iterator(path));
            }
        }
    
        DirIterator begin() {
            return DirIterator(it_);
        }
    
        DirIterator end() {
            if (recursive_) {
                return DirIterator(std::filesystem::recursive_directory_iterator{});
            }
            return DirIterator(std::filesystem::directory_iterator{});
        }
    
    private:
        std::variant<std::filesystem::directory_iterator, std::filesystem::recursive_directory_iterator> it_;
        bool recursive_;
};