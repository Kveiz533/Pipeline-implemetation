#include "Processing.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(DropNulloptTest, DropNullopt) {
    std::vector<std::optional<int>> input = {1, std::nullopt, 3, std::nullopt, 5};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 3, 5));
}


TEST(DropNulloptTest, BasicFunctionality) {
    std::vector<std::optional<int>> data = {1, std::nullopt,2,std::nullopt,3,std::nullopt};

    auto result = AsDataFlow(data) | DropNullopt() | AsVector();

    EXPECT_THAT(result, ::testing::ElementsAre(1, 2, 3));
}


TEST(DropNulloptTest, AllNullopt) {
    std::vector<std::optional<int>> data = {std::nullopt,std::nullopt,std::nullopt};
    auto result = AsDataFlow(data) | DropNullopt() | AsVector();

    EXPECT_TRUE(result.empty());
}


TEST(DropNulloptTest, ComplexPipeline) {
    std::vector<std::optional<int>> data = {1,std::nullopt,2,std::nullopt,3,4,std::nullopt};

    auto without_nulls = AsDataFlow(data) | DropNullopt() | AsVector();

    auto result = AsDataFlow(without_nulls)
                | Transform([](const std::optional<int>& opt) { return *opt * 2; })
                | Filter([](int x) { return x > 4; })
                | AsVector();

    EXPECT_THAT(result, ::testing::ElementsAre(6, 8));
}