#include <processing.h>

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

TEST(AggregateByKeyExtraTest, ConcatenateStringsByFirstLetter) {
    std::vector<std::string> input = {
        "apple", "apricot", "banana", "avocado", "blueberry", "almond"
    };

    auto result = AsDataFlow(input)
        | AggregateByKey(
            std::string{}, 
            [](const std::string& token, std::string& acc) {
                if (acc.empty()) {
                    acc = token;
                } else {
                    acc += "," + token;
                }
            },
            [](const std::string& token) {
                return token.front();
            }
        )
        | AsVector();

    ASSERT_THAT(
        result,
        ::testing::ElementsAre(
            std::make_pair('a', std::string("apple,apricot,avocado,almond")),
            std::make_pair('b', std::string("banana,blueberry"))
        )
    );
}

TEST(AggregateByKeyExtraTest, SumValuesByParity) {
    std::vector<int> input = {1, 2, 3, 4, 5, 6, 7};

    auto result = AsDataFlow(input)
        | AggregateByKey(
            0,
            [](int value, int& acc) { acc += value; },
            [](int value) { return static_cast<int>(value % 2); }
        )
        | AsVector();

    ASSERT_THAT(result, ::testing::ElementsAre(std::make_pair(1, 16), std::make_pair(0, 12)));
}