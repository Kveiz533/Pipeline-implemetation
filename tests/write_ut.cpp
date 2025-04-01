#include "Processing.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(WriteTest, Write) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    std::stringstream file_emulator;
    auto result = AsDataFlow(input) | Write(file_emulator, '|');
    ASSERT_EQ(file_emulator.str(), "1|2|3|4|5|");
}


TEST(WriteTest, EmptyInput) {
    std::vector<int> empty;
    std::stringstream output;
    
    AsDataFlow(empty) | Write(output, ',');
    
    EXPECT_TRUE(output.str().empty());
}


TEST(WriteTest, MultipleOutputStreams) {
    std::vector<int> data = {1, 2, 3};
    std::stringstream out1, out2;
    
    auto flow = AsDataFlow(data);
    flow | Write(out1, '|');
    flow | Write(out2, ',');
    
    EXPECT_EQ(out1.str(), "1|2|3|");
    EXPECT_EQ(out2.str(), "1,2,3,");
}