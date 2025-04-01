#include "Processing.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(TransformTest, PowerOfTwo) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input) | Transform([](int x) { return x * x; }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 4, 9, 16, 25));
}

TEST(TransformTest, FromStringToInt) {
    std::vector<std::stringstream> files(2);
    files[0] << "1 2 3 4 5";
    files[1] << "6 7 8 9 10";
    auto result = AsDataFlow(files) | Split(" ") | Transform([](const std::string& str) { return std::stoi(str); }) | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 2, 3, 4, 5, 6, 7, 8, 9, 10));
}


TEST(TransformTest, CustomStructTransform) {
    struct Person {
        std::string name;
        int age;
    };
    
    std::vector<Person> people = {{"Alice", 30}, {"Bob", 25}};
    auto result = AsDataFlow(people)
                | Transform([](const Person& p) { 
                    return p.name + " (" + std::to_string(p.age) + ")"; 
                })
                | AsVector();
    
    EXPECT_THAT(result, ::testing::ElementsAre("Alice (30)", "Bob (25)"));
}


TEST(TransformTest, OptionalTransform) {
    std::vector<std::optional<int>> data = {1, std::nullopt, 2};
    auto result = AsDataFlow(data)
                | Transform([](const auto& opt) { 
                    return opt.value_or(0) * 2;})
                | AsVector();
    
    EXPECT_THAT(result, ::testing::ElementsAre(2, 0, 4));
}