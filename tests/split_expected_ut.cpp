#include "Processing.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <expected>

struct Department {
    std::string name;

    bool operator==(const Department& other) const {
        return name == other.name;
    }
};

std::expected<Department, std::string> ParseDepartment(const std::string& str) {
    if (str.empty()) {
        return std::unexpected("Department name is empty");
    }
    if (str.contains(' ')) {
        return std::unexpected("Department name contains space");
    }
    return Department{str};
}

TEST(SplitExpectedTest, SplitExpected) {
    std::vector<std::stringstream> files(1);
    files[0] << "good-department|bad department||another-good-department";
    auto [unexpected_flow, good_flow] = AsDataFlow(files) | Split("|") | Transform(ParseDepartment) | SplitExpected();

    std::stringstream unexpected_file;
    unexpected_flow | Write(unexpected_file, '.');

    auto expected_result = good_flow | AsVector();

    ASSERT_EQ(unexpected_file.str(), "Department name contains space.Department name is empty.");
    ASSERT_THAT(expected_result, testing::ElementsAre(Department{"good-department"}, Department{"another-good-department"}));
}


TEST(SplitExpectedTest, BasicSplit) {
    std::vector<std::expected<int, std::string>> data = {
        std::expected<int, std::string>{1},
        std::expected<int, std::string>{std::unexpected{"error1"}},
        std::expected<int, std::string>{2},
        std::expected<int, std::string>{std::unexpected{"error2"}}
    };

    auto [errors, values] = AsDataFlow(data) | SplitExpected();

    std::stringstream err_stream;
    errors | Write(err_stream, ';');
    EXPECT_EQ(err_stream.str(), "error1;error2;");

    auto vals = values | AsVector();
    EXPECT_THAT(vals, ::testing::ElementsAre(1, 2));
}


TEST(SplitExpectedTest, AllInvalid) {
    std::vector<std::expected<int, const char*>> data = {
        std::expected<int, const char*>{std::unexpected{"fail1"}},
        std::expected<int, const char*>{std::unexpected{"fail2"}}
    };

    auto [errors, values] = AsDataFlow(data) | SplitExpected();

    auto errs = errors | AsVector();
    EXPECT_THAT(errs, ::testing::ElementsAre("fail1", "fail2"));
}


TEST(SplitExpectedTest, AllValid) {
    std::vector<std::expected<std::string, int>> data = {
        std::expected<std::string, int>{"a"},
        std::expected<std::string, int>{"b"}
    };

    auto [errors, values] = AsDataFlow(data) | SplitExpected();

    EXPECT_THAT(values | AsVector(), ::testing::ElementsAre("a", "b"));
}

TEST(SplitExpectedTest, CustomTypes) {
    struct Value { int x; };
    struct Error { std::string msg; };

    std::vector<std::expected<Value, Error>> data = {
        std::expected<Value, Error>{Value{1}},
        std::expected<Value, Error>{std::unexpected{Error{"problem"}}},
        std::expected<Value, Error>{Value{2}}
    };

    auto [errors, values] = AsDataFlow(data) | SplitExpected();

    EXPECT_THAT(values | Transform([](const Value& v) { return v.x; }) | AsVector(),
              ::testing::ElementsAre(1, 2));
    EXPECT_THAT(errors | Transform([](const Error& e) { return e.msg; }) | AsVector(),
              ::testing::ElementsAre("problem"));
}
