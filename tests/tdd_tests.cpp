#include <gtest/gtest.h>
#include "../src/matlib.h"

// addition tests
TEST(MatLib, Add_001) {
    EXPECT_EQ(mat_add(1, 1), 2);
}

TEST(MatLib, Add_002) {
    EXPECT_EQ(mat_add(-5, -6), -11);
}

TEST(MatLib, Add_003) {
    EXPECT_EQ(mat_add(-5, 7), 2);
}

// subtraction tests
TEST(MatLib, Substract_001) {
    EXPECT_EQ(mat_sub(5, 1), 4);
}

// multiplication tests
TEST(MatLib, Multiply_001) {
    EXPECT_EQ(mat_mul(4, 5), 20); 
}

TEST(MatLib, Multiply_002) {
    EXPECT_EQ(mat_mul(51, 0), 0); 
}

// division tests
TEST(MatLib, Divide_001) {
    EXPECT_THROW(mat_div(4, 0), std::runtime_error);
}

TEST(MatLib, Divide_002) {
    EXPECT_EQ(mat_div(4, 2), 2);
}

TEST(MatLib, Divide_003) {
    EXPECT_EQ(mat_div(-10, 2), -5);
    EXPECT_EQ(mat_div(10, -2), -5);
    EXPECT_EQ(mat_div(-10, -2), 5);
}

TEST(MatLib, Divide_004) {
    EXPECT_DOUBLE_EQ(mat_div(1, 4), 0.25);
}

// factorial tests
TEST(MatLib, Factorial_001) {
    EXPECT_THROW(mat_fac(4.1), std::invalid_argument);
}

TEST(MatLib, Factorial_002) {
    EXPECT_THROW(mat_fac(-3), std::invalid_argument);
}

TEST(MatLib, Factorial_003) {
    EXPECT_THROW(mat_fac(70), std::out_of_range);
}

TEST(MatLib, Factorial_004) {
    EXPECT_NEAR(mat_fac(69), 1.71122e+98, 1e93);
}

TEST(MatLib, Factorial_005) {
    EXPECT_EQ(mat_fac(0), 1);
}

TEST(MatLib, Factorial_006) {
    EXPECT_EQ(mat_fac(1), 1);
}

// root tests
TEST(MatLib, Root_001) {
    EXPECT_EQ(mat_root(9, 2), 3);
}

TEST(MatLib, Root_002) {
    EXPECT_THROW(mat_root(-5, 4), std::invalid_argument);
}

TEST(MatLib, Root_003) {
    EXPECT_EQ(mat_root(-27, 3), -3);
}

TEST(MatLib, Root_004) {
    EXPECT_EQ(mat_root(0, 2), 0);
}

TEST(MatLib, Root_005) {
    EXPECT_EQ(mat_root(1, 5), 1);
}

TEST(MatLib, Root_006) {
    EXPECT_EQ(mat_root(4, -2), 0.5);
}

TEST(MatLib, Root_007) {
    EXPECT_THROW(mat_root(9, 0), std::invalid_argument);
}

// modulo tests
TEST(MatLib, Modulo_001) {
    EXPECT_EQ(mat_mod(10, 3), 1);
}

TEST(MatLib, Modulo_002) {
    EXPECT_EQ(mat_mod(10, -3), 1);
}

TEST(MatLib, Modulo_003) {
    EXPECT_EQ(mat_mod(-10, 3), -1);
}

TEST(MatLib, Modulo_004) {
    EXPECT_EQ(mat_mod(-10, -3), -1);
}

TEST(MatLib, Modulo_005) {
    EXPECT_EQ(mat_mod(-10, -3), -1);
}

TEST(MatLib, Modulo_006) {
    EXPECT_THROW(mat_mod(10, 0), std::invalid_argument);
}

// power tests
TEST(MatLib, Power_001) {
    EXPECT_EQ(mat_pow(4, 2), 16);
}

TEST(MatLib, Power_002) {
    EXPECT_EQ(mat_pow(4, 0), 1);
}

TEST(MatLib, Power_003) {
    EXPECT_THROW(mat_pow(0, -2), std::invalid_argument);
}

TEST(MatLib, Power_004) {
    EXPECT_THROW(mat_pow(0, 0), std::invalid_argument);
}

TEST(MatLib, Power_005) {
    EXPECT_EQ(mat_pow(-5, -2), 0.04);
}
