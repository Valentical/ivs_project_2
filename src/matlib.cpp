/**
 * @file matlib.cpp
 * @author Simon Manasek (xmanass00)
 * @brief Implementation file for the mathematical library
 */

#include "matlib.h"

/**
 * @brief Arithmetic addition of two doubles
 * @param a the first addend
 * @param b the second addend
 * @return sum of a and b
 */
double mat_add(const double a, const double b) {
    return a + b;
}

/**
 * @brief Arithmetic subtraction of two doubles
 * @param a the minuend (number being subtracted from)
 * @param b the subtrahend (number to subtract)
 * @return difference of a and b 
 */
double mat_sub(const double a, const double b) {
    return a - b;
}

/**
 * @brief Arithmetic multiplication of two doubles
 * @param a the multiplier
 * @param b the multiplicand
 * @return product of a and b
 */
double mat_mul(const double a, const double b) {
    return a * b;
}

/**
 * @brief Arithmetic division of two doubles
 * @param a the dividend (numerator)
 * @param b the divisor (denominator)
 * @return quotient of a divided by b 
 * @throws std::runtime_error if the divisor (b) is zero
 */
double mat_div(const double a, const double b) {
    if (b == 0) {
        throw std::runtime_error("Division by zero");
    }
    else {
        return a / b;
    }
}

/**
 * @brief Calculates a base raised to a given power
 * @param base the base value
 * @param exp the exponent (power) to raise the base to
 * @return result of base raised to the power of exp 
 * @throws std::invalid_argument if the base is zero and the exponent is non-positive
 */
double mat_pow(const double base, const double exp) {
    if (base == 0 && exp < 0) {
        throw std::invalid_argument("Zero base with negative exponent");
    }
    if (base == 0 && exp <= 0) {
        throw std::invalid_argument("Power with zero base and non-positive exponent");
    }
    return pow(base, exp);
}

/**
 * @brief Calculates the nth root of a base number
 * @param base the number to find the root of
 * @param exp the degree of the root
 * @return the n-th root of the base 
 * @throws std::invalid_argument if the exponent is zero, or if calculating an even root of a negative number
 */
double mat_root(const double base, const double exp) {
    if (exp == 0) {
        throw std::invalid_argument("Root by zero is undefined");
    }

    if (base < 0 && fmod(exp, 2.0) == 0) {
        throw std::invalid_argument("Even root of a negative number");
    }

    if (base < 0) {
        return -pow(-base, 1.0/exp);
    }

    return pow(base, 1/exp);
}

/**
 * @brief Calculates the factorial of a number
 * @param a the number to calculate the factorial for 
 * @return the factorial of a 
 * @throws std::invalid_argument if the input is a negative number or not a whole integer
 * @throws std::out_of_range if the input is greater than 69 (results in overflow)
 */
double mat_fac(const double a) {
    if (a < 0 || (fmod(a, 1.0) != 0.0)) {
        throw std::invalid_argument("Factorial requires non-negative integer");
    }
    if (a > 69) {
        throw std::out_of_range("Resutl too large"); // Note: You have a minor typo here ("Resutl") in your original code
    }

    if (a == 1 || a == 0) {
        return 1;
    }

    if (a > 1) {
        return a * mat_fac(a - 1);
    }
    else {
        return 0;
    }
}

/**
 * @brief Calculates the remainder of a division
 * @param a the dividend
 * @param b the divisor
 * @return the remainder of a divided by b 
 * @throws std::invalid_argument if the divisor (b) is zero
 */
double mat_mod(const double a, const double b) {
    if (b == 0) {
        throw std::invalid_argument("Modulo by zero");
    }
    
    return fmod(a,b);
}