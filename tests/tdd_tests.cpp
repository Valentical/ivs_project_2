// create comments
TEST(MathLib, Add_001) {
    EXPECT_EQ(Add(1, 1), 2);
    //EXPECT_EQ(Add(2, -5), -3);
}

TEST(MathLib, Substract_001) {
    EXPECT_EQ(Sub(5, 1), 4);
    EXPECT_EQ(Add(2, 5), -3);
}

TEST(MathLib, Multiply_001) {
    EXPECT_EQ(Mul(4, 5), 20);
}

TEST(MathLib, Divide_001) {
    EXPECT_THROW(Div(4, 0), std::division_by_zero);
}

TEST(MathLib, Divide_002) {
    EXPECT_EQ(Div(4, 2), 2);
}

TEST(MathLib, Factorial_001) {
    EXPECT_THROW(Fact(4.1), std::invalid_argument);
}

TEST(MathLib, Factorial_002) {
    EXPECT_THROW(Fact(-3), std::invalid_argument);
}

TEST(MathLib, Factorial_003) {
    EXPECT_THROW(Fact(70), std::out_of_range);
}

TEST(MathLib, Factorial_004) {
    EXPECT_EQ(Fact(69), 1.71122e+98);
}

TEST(MathLib, Root_001) {
    EXPECT_EQ(Root(9, 2), 3);
}

TEST(MathLib, Root_002) {
    EXPECT_THROW(Root(-5, 4), std::invalid_argument);
}

TEST(MathLib, Root_003) {
    EXPECT_EQ(Root(-27, 3), 3);
}
