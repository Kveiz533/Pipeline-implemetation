#include "Processing.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cctype>

TEST(FilterTest, FilterEven) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input) | Filter([](int x) { return x % 2 == 0; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(2, 4));
}

TEST(FilterTest, FilterUpperCase) {
    std::vector<std::string> input = {"hello", "world", "HELLO", "WORLD"};
    auto result =
        AsDataFlow(input)
            | Filter([](const std::string& x) { return std::all_of(x.begin(), x.end(), [](char c) { return std::isupper(c); }); })
            | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("HELLO", "WORLD"));
}


TEST(ComplexPipelineTest, MultipleOperations1) {
    std::vector<std::pair<std::string, int>> data = {
        {"a", 1}, {"b", 2}, {"a", 3}, {"c", 4}, {"b", 5}
    };
    
    auto result = AsDataFlow(data)
                | Transform([](const auto& kv) { return std::pair{kv.first, kv.second * 2}; })
                | Filter([](const auto& kv) { return kv.second >= 4; })
                | AsVector();
    
    EXPECT_THAT(result, ::testing::ElementsAre(
        std::pair<std::string, int>{"b", 4},
        std::pair<std::string, int>{"a", 6},
        std::pair<std::string, int>{"c", 8},
        std::pair<std::string, int>{"b", 10}
    ));
}


TEST(ComplexPipelineTest, MultipleOperations2) {
    std::vector<int> data = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(data)
                | Transform([](int x) { return x + 10; })
                | Filter([](int x) { return x % 2 == 1; })
                | Transform([](int x) { return x * 2; })
                | AsVector();
    EXPECT_THAT(result, ::testing::ElementsAre(22, 26, 30));
}


TEST(ComplexPipelineTest, ReadAndFilterFiles) {
    bool recursive = true;
    auto result = Dir("../../tests/Tests", recursive) 
                | OpenFiles()
                | Split("\n")
                | Filter([](const std::string& line) { return !line.empty(); })
                | AsVector();
    EXPECT_EQ(result.size(), 12);
}


TEST(FilterTest, SimpleFilterFileTest) {
    std::vector<std::stringstream> current(1);
    
    Dir("../../tests/Tests", true) 
        | Filter([](const auto& entry) { 
            return entry.path().extension() == ".txt";
        })
        | Transform([](const auto& entry) { 
            return entry.path().filename().string();
        })
        | Write(current[0], ' '); 


    std::vector<std::string> result;
    std::string file;
    while (std::getline(current[0], file, ' ')) {
        if (!file.empty()) {
            result.push_back(file);
        }
    }

    std::sort(result.begin(), result.end());

    ASSERT_THAT(result, testing::ElementsAre("a.txt", "b.txt", "c.txt", "f.txt", "u.txt"));
}