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

TEST(JoinExtraTest, EmptyLeftYieldsEmpty) {
    std::vector<KV<int, std::string>> left;
    std::vector<KV<int, std::string>> right = {{1, "A"}, {2, "B"}};

    auto result = AsDataFlow(left)
        | Join(AsDataFlow(right))
        | AsVector();

    ASSERT_TRUE(result.empty());
}

struct Order {
    int order_id;
    int customer_id;
    std::string item;

    bool operator==(Order const& other) const = default;
};

struct Customer {
    int id;
    std::string name;

    bool operator==(Customer const& other) const = default;
};

TEST(JoinExtraTest, JoinOrdersWithCustomersAndExtractNames) {
    std::vector<Order> orders = {
        {465, 1, "Matan"}, {6, 2, "OP"}, {6, 3, "Linal"}, {6, 4, "ISRPO"}
    };

    std::vector<Customer> customers = {
        {1, "Dalevskya Olga"}, {2, "Vlag Sergy"}, {3, "Dalevskya"}
    };

    auto result = AsDataFlow(orders)
        | Join(
            AsDataFlow(customers),
            [](Order const& o) { return o.customer_id; },
            [](Customer const& c) { return c.id; }
        ) | AsVector();

    ASSERT_THAT(
        result,
        testing::ElementsAre(
            JoinResult<Order, Customer>{ Order{465, 1, "Matan"}, Customer{1, "Dalevskya Olga"} },
            JoinResult<Order, Customer>{ Order{6, 2, "OP"}, Customer{2, "Vlag Sergy"} },
            JoinResult<Order, Customer>{ Order{6, 3, "Linal"}, Customer{3, "Dalevskya"} },
            JoinResult<Order, Customer>{ Order{6, 4, "ISRPO"}, std::nullopt }
        )
    );
}