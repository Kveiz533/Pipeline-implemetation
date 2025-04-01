#include "Processing.h"

#include <format>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(ReadTest, ByNewLine) {
    std::vector<std::stringstream> files(2);
    files[0] << "1\n2\n3\n4\n5";
    files[1] << "6\n7\n8\n9\n10";
    auto result = AsDataFlow(files) | Split("\n") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("1", "2", "3", "4", "5", "6", "7", "8", "9", "10"));
}

TEST(ReadTest, BySpace) {
    std::vector<std::stringstream> files(2);
    files[0] << "1 2 3 4 5";
    files[1] << "6 7 8 9 10";
    auto result = AsDataFlow(files) | Split(" ") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("1", "2", "3", "4", "5", "6", "7", "8", "9", "10"));
}

TEST(ReadTest, NoDelimiters) {
    std::vector<std::stringstream> files(2);
    files[0] << "1 2 3 4 5";
    files[1] << "6 7 8 9 10";
    auto result = AsDataFlow(files) | Split("") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("1 2 3 4 5", "6 7 8 9 10"));
}


TEST(ReadTest, ByManyDelimiters) {
    std::vector<std::stringstream> files(2);
    files[0] << "1..2,,3, 4 5";
    files[1] << "6, 7,8\n 9,10";
    auto result = AsDataFlow(files) | Split(",\n.") | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("1", "", "2", "", "3", " 4 5", "6", " 7", "8", " 9", "10"));
}


TEST(ReadTest, FreeDirectory) {
    bool recursive = false;
    auto result = Dir("../../tests/Tests", recursive) 
        | Filter([](const std::filesystem::path& p){ return p.extension() == ".pdf"; })
        | OpenFiles()
        | Split("\n ,.;")
        | Transform([](std::string token) {
          std::transform(token.begin(), token.end(), token.begin(),
                         [](unsigned char c) { return std::tolower(c); });
          return token;})
        | AggregateByKey(
            0uz, 
            [](const std::string&, size_t& count) { ++count;},
            [](const std::string& token) { return token;}
          )
        | Transform([](const std::pair<std::string, size_t>& stat) { return std::format("{} - {} \n", stat.first, stat.second);})
        | AsVector();
    EXPECT_TRUE(result.empty());
}


TEST(ReadTest, NotFreeDirectory) {
    bool recursive = false;
    auto result = Dir("../../tests/Tests", recursive) 
        | Filter([](const std::filesystem::path& p){ return p.extension() == ".txt"; })
        | OpenFiles()
        | Split("\n ,.;")
        | Transform([](std::string token) {
          std::transform(token.begin(), token.end(), token.begin(),
                         [](unsigned char c) { return std::tolower(c); });
          return token;})
        | AggregateByKey(
            0uz, 
            [](const std::string&, size_t& count) { ++count;},
            [](const std::string& token) { return token;}
          )
        | Transform([](const std::pair<std::string, size_t>& stat) { return std::format("{} - {} \n", stat.first, stat.second);})
        | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("ddd - 5 \n", "sss - 2 \n", "nnnnnnn - 1 \n", "aasssa - 1 \n"));
}


TEST(ReadTest, NotFreeDirectories) {
    bool recursive = true;
    auto result = Dir("../../tests/Tests", recursive) 
        | Filter([](const std::filesystem::path& p){ return p.extension() == ".txt"; })
        | OpenFiles()
        | Split("\n ,.;")
        | Transform([](std::string token) {
          std::transform(token.begin(), token.end(), token.begin(),
                         [](unsigned char c) { return std::tolower(c); });
          return token;})
        | AggregateByKey(
            0uz, 
            [](const std::string&, size_t& count) { ++count;},
            [](const std::string& token) { return token;}
          )
        | Transform([](const std::pair<std::string, size_t>& stat) { return std::format("{} - {} \n", stat.first, stat.second);})
        | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("ddd - 6 \n", "sss - 2 \n", "nnnnnnn - 1 \n", "aasssa - 1 \n", "ghhhgg - 1 \n"));
}