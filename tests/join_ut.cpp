#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

struct Student {
    uint64_t group_id;
    std::string name;

    bool operator==(const Student& other) const = default;
};

struct Group {
    uint64_t id;
    std::string name;

    bool operator==(const Group& other) const = default;
};

TEST(SimpleTest, JoinKV) {
    std::vector<KV<int, std::string>> left = {{0, "a"}, {1, "b"}, {2, "c"}, {3, "d"}, {1, "e"}};
    std::vector<KV<int, std::string>> right = {{0, "f"}, {1, "g"}, {3, "i"}};

    auto left_flow = AsDataFlow(left);
    auto right_flow = AsDataFlow(right);
    auto result = left_flow | Join(right_flow) | AsVector();

    ASSERT_THAT(
        result,
        testing::ElementsAre(
            JoinResult<std::string, std::string>{"a", "f"},
            JoinResult<std::string, std::string>{"b", "g"},
            JoinResult<std::string, std::string>{"c", std::nullopt},
            JoinResult<std::string, std::string>{"d", "i"},
            JoinResult<std::string, std::string>{"e", "g"}
        )
    );
}

TEST(SimpleTest, JoinComparators) {
    std::vector<Student> students = {{0, "a"}, {1, "b"}, {2, "c"}, {3, "d"}, {1, "e"}};
    std::vector<Group> groups = {{0, "f"}, {1, "g"}, {3, "i"}};

    auto students_flow = AsDataFlow(students);
    auto groups_flow = AsDataFlow(groups);

    auto result =
        students_flow
            | Join(
                groups_flow,
                [](const Student& student) { return student.group_id; },
                [](const Group& group) { return group.id; })
            | AsVector()
    ;

    ASSERT_THAT(
        result,
        testing::ElementsAre(
            JoinResult<Student, Group>{Student{0, "a"}, Group{0, "f"}},
            JoinResult<Student, Group>{Student{1, "b"}, Group{1, "g"}},
            JoinResult<Student, Group>{Student{2, "c"}, std::nullopt},
            JoinResult<Student, Group>{Student{3, "d"}, Group{3, "i"}},
            JoinResult<Student, Group>{Student{1, "e"}, Group{1, "g"}}
        )
    );
}


TEST(JoinTest, BasicJoin) {
    std::vector<KV<int, std::string>> left = {
        {1, "Alice"},
        {2, "Bob"},
        {3, "Charlie"}
    };
    
    std::vector<KV<int, std::string>> right = {
        {1, "Engineer"},
        {2, "Manager"},
        {4, "Intern"}
    };

    auto result = AsDataFlow(left) 
                | Join(AsDataFlow(right))
                | AsVector();

    std::sort(result.begin(), result.end(), 
        [](const auto& a, const auto& b) { return a.base < b.base; });

    EXPECT_THAT(result, ::testing::ElementsAre(
        JoinResult<std::string, std::string>{"Alice", "Engineer"},
        JoinResult<std::string, std::string>{"Bob", "Manager"},
        JoinResult<std::string, std::string>{"Charlie", std::nullopt}
    ));
}


TEST(JoinTest, MultipleMatches) {
    std::vector<KV<int, std::string>> left = {
        {1, "A"},
        {1, "B"},
        {2, "C"}
    };
    
    std::vector<KV<int, std::string>> right = {
        {1, "X"},
        {1, "Y"},
        {2, "Z"}
    };

    auto result = AsDataFlow(left) 
                | Join(AsDataFlow(right))
                | AsVector();

    EXPECT_EQ(result.size(), 5);
    
    EXPECT_THAT(result, ::testing::Contains(JoinResult<std::string, std::string>{"A", "X"}));
    EXPECT_THAT(result, ::testing::Contains(JoinResult<std::string, std::string>{"A", "Y"}));
    EXPECT_THAT(result, ::testing::Contains(JoinResult<std::string, std::string>{"B", "X"}));
}


TEST(JoinTest, EmptyInput) {
    std::vector<KV<int, std::string>> left;
    std::vector<KV<int, std::string>> right = {
        {1, "X"},
        {2, "Y"}
    };

    auto result = AsDataFlow(left) 
                | Join(AsDataFlow(right))
                | AsVector();

    EXPECT_TRUE(result.empty());
}


TEST(JoinTest, DifferentValueTypes) {
    std::vector<KV<int, std::string>> left = {
        {1, "Alice"},
        {2, "Bob"}
    };
    
    std::vector<KV<int, double>> right = {
        {1, 100.5},
        {3, 200.0}
    };

    auto result = AsDataFlow(left) 
                | Join(AsDataFlow(right))
                | AsVector();

    EXPECT_THAT(result, ::testing::ElementsAre(
        JoinResult<std::string, double>{"Alice", 100.5},
        JoinResult<std::string, double>{"Bob", std::nullopt}
    ));
}