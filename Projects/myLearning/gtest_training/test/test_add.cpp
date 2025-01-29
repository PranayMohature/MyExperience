#include <gtest/gtest.h>

extern "C"{
    #include "../src/add.cpp"
}


TEST(add, PositiveNumbers) {
    EXPECT_EQ(add(2,2),4);
}

TEST(sub, NegativeNumbers) {
    EXPECT_EQ(sub(4,2), 2);
}