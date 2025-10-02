#pragma once

#include <filesystem>
#include <variant>

class Dir {
public:
    class DirIterator {
    public:
        DirIterator(auto begin, auto end) : it_begin_(begin), it_end_(end) {
            updatePath(); 
        }

        std::filesystem::path& operator*() const {
            return path_; 
        }

        DirIterator& operator++() {
            std::visit([this](auto& iterator) { ++iterator; }, it_begin_);
            updatePath(); 
            return *this;
        }

        bool operator!=(const DirIterator& other) const {
            return it_begin_ != other.it_begin_;
        }

    private:
        void updatePath() {
            std::visit([this](auto& iterator) {
                if (it_begin_ != it_end_) {
                    path_ = iterator->path(); 
                } else {
                    path_.clear(); 
                }
            }, it_begin_);
        }

        std::variant<std::filesystem::directory_iterator, std::filesystem::recursive_directory_iterator> it_begin_;
        std::variant<std::filesystem::directory_iterator, std::filesystem::recursive_directory_iterator> it_end_;
        mutable std::filesystem::path path_;
    };

    Dir(const char* path, bool recursive)
        : recursive_(recursive) {
        if (recursive) {
            it_begin_ = std::filesystem::recursive_directory_iterator(path);
            it_end_ = std::filesystem::recursive_directory_iterator{};
        } else {
            it_begin_ = std::filesystem::directory_iterator(path);
            it_end_ = std::filesystem::directory_iterator{}; 
        }
    }

    DirIterator begin() {
        return DirIterator(it_begin_, it_end_);
    }

    DirIterator end() {
        return DirIterator(it_end_, it_end_); 
    }

private:
    std::variant<std::filesystem::directory_iterator, std::filesystem::recursive_directory_iterator> it_begin_;
    std::variant<std::filesystem::directory_iterator, std::filesystem::recursive_directory_iterator> it_end_;
    bool recursive_;
};