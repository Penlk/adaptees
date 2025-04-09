#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <sstream>

TEST(WriteTest, Write) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    std::stringstream file_emulator;
    auto result = AsDataFlow(input) | Write(file_emulator, '|');
    ASSERT_EQ(file_emulator.str(), "1|2|3|4|5|");
}

TEST(IntegrationTest, CombinedTransformFilterAndWrite) {
    std::vector<int> numbers = {1, 2, 3, 4, 5, 6};

    std::ostringstream out;
    AsDataFlow(numbers)
        | Transform([](int x) { return x * x; })
        | Filter([](int x) { return x > 10; })
        | Write(out, ',');
    ASSERT_EQ(out.str(), "16,25,36,");
}

TEST(WriteTest, WriteEmptyFlowProducesEmptyOutput) {
    std::vector<int> empty;
    std::ostringstream out;

    AsDataFlow(empty) | Write(out, ',');
    ASSERT_EQ(out.str(), "");
}