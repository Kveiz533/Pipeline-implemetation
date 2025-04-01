#include "Processing.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

struct Employee {
    uint64_t department_id;
    std::string name;

    bool operator==(const Employee& other) const = default;
};

TEST(AggregateByKeyTest, CountingAggregatedValues) {
    std::vector<std::string> input = {"name4", "name0", "name1", "name0", "name2", "name0", "name1"};

    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                std::size_t{0},
                [](const std::string&, std::size_t& accumulated) { ++accumulated; },
                [](const std::string& token) { return token; }
            )
            | AsVector();

    ASSERT_THAT(
        result,
        ::testing::ElementsAre(
            std::make_pair("name4", 1),
            std::make_pair("name0", 3),
            std::make_pair("name1", 2),
            std::make_pair("name2", 1)
        )
    );
}

TEST(AggregateByKeyTest, AggregatingWithSeveralOutputsForEachKey) {
    std::vector<Employee> employees = {
        {3, "name1"},
        {1, "name1"},
        {1, "name2"},
        {2, "name1"},
        {2, "name2"},
        {2, "name3"}
    };

    auto result =
        AsDataFlow(employees)
            | AggregateByKey(
                std::vector<Employee>{},
                [](const Employee& employee, std::vector<Employee>& accumulated) {
                    if (accumulated.size() == 2) {
                        return;
                    }
                    accumulated.push_back(employee);
                },
                [](const Employee& employee) { return employee.department_id; }
            )
            | AsVector();

    ASSERT_THAT(
        result,
        ::testing::ElementsAre(
            std::make_pair(3, std::vector<Employee>{Employee{3, "name1"}}),
            std::make_pair(1, std::vector<Employee>{Employee{1, "name1"}, Employee{1, "name2"}}),
            std::make_pair(2, std::vector<Employee>{Employee{2, "name1"}, Employee{2, "name2"}})
        )
    );
}


TEST(AggregateByKeyTest, ConcatenateStrings) {
    std::vector<KV<int, std::string>> data = {
        {1, "apple"},
        {2, "banana"},
        {1, "orange"},
        {3, "grape"},
        {2, "melon"}
    };

    auto result = AsDataFlow(data)
                | AggregateByKey(
                    std::string{},
                    [](const auto& elem, std::string& acc) { 
                        if (!acc.empty()) acc += ", ";
                        acc += elem.value; 
                    },
                    [](const auto& elem) { return elem.key; }
                  )
                | AsVector();

    std::sort(result.begin(), result.end());

    EXPECT_THAT(result, ::testing::ElementsAre(
        ::testing::Pair(1, "apple, orange"),
        ::testing::Pair(2, "banana, melon"),
        ::testing::Pair(3, "grape")
    ));
}


struct Product {
    std::string category;
    double price;
    int quantity;
};


TEST(AggregateByKeyTest, CustomTypeAggregation) {
    std::vector<Product> products = {
        {"electronics", 999.99, 2},
        {"clothing", 49.99, 5},
        {"electronics", 1299.99, 1},
        {"clothing", 29.99, 10}
    };

    auto result = AsDataFlow(products)
                | AggregateByKey(
                    0.0,
                    [](const Product& p, double& total) { 
                        total += p.price * p.quantity; 
                    },
                    [](const Product& p) { return p.category; }
                  )
                | AsVector();

    std::sort(result.begin(), result.end());

    EXPECT_DOUBLE_EQ(result[0].second, 49.99*5 + 29.99*10);
    EXPECT_DOUBLE_EQ(result[1].second, 999.99*2 + 1299.99*1); 
}