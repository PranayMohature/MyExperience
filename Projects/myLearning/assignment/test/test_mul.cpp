#include <gtest/gtest.h>

extern "C"{
    #include "../src/add.c"
}

// test cases MYClass.
// TEST(Multiply, PositiveNumbers) {
//     EXPECT_EQ(Multiply(2,2),4);
// }
// TEST(Multiply, NegativeNumbers) {
//     EXPECT_EQ(Multiply(-4,2), -8);
// }


//test_F TEST CASES

class MyClassTest : public ::testing::Test {
protected:
    void SetUp() override {
        // This method is called before each test.
        // You can set up resources here if needed.
        std::cout << "Setting up test..." << std::endl;
    }

    void TearDown() override {
        // This method is called after each test.
        // You can clean up resources here if needed.
        std::cout << "Tearing down test..." << std::endl;
    }
};

TEST_F(MyClassTest, AddPositiveNumbers) {
    EXPECT_EQ(Add(2, 3), 5);
    EXPECT_EQ(Multiply(4, 2), 8);
}

TEST_F(MyClassTest, AddNegativeNumbers) {
    EXPECT_EQ(Add(-2, -3), -5);
    EXPECT_EQ(Add(0, -3), -3);
}

TEST_F(MyClassTest, MultiplyNegativeNumbers) {
    EXPECT_EQ(Multiply(-2, 3), -6);
    EXPECT_EQ(Multiply(-2, -3), 6);
}

TEST_F(MyClassTest, MultiplyByZero) {
    EXPECT_EQ(Multiply(5, 0), 0);
}
