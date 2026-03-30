/**
 * @file matlib.h
 * @author Simon Manasek (xmanass00)
 * @brief Header file for mathematical library
 */

#ifndef MATLIB_H
#define MATLIB_H
#include <cmath>
#include <stdexcept>

/**
 * @brief Arithmetic addition of two doubles
 * @param a the first addend
 * @param b the second addend
 * @return sum of a and b
 */
double mat_add(const double a, const double b); 

/**
 * @brief Arithmetic subtraction of two doubles
 * @param a the minuend (number being subtracted from)
 * @param b the subtrahend (number to subtract)
 * @return difference of a and b 
 */
double mat_sub(const double a, const double b);

/**
 * @brief Arithmetic multiplication of two doubles
 * @param a the multiplier
 * @param b the multiplicand
 * @return product of a and b
 */
double mat_mul(const double a, const double b);

/**
 * @brief Arithmetic division of two doubles
 * @param a the dividend (numerator)
 * @param b the divisor (denominator)
 * @return quotient of a divided by b 
 */
double mat_div(const double a, const double b);

/**
 * @brief Calculates a base raised to a given power
 * @param base the base value
 * @param exp the exponent (power) to raise the base to
 * @return result of base raised to the power of exp 
 */
double mat_pow(const double base, const double exp);

/**
 * @brief Calculates the nth root of a base number
 * @param base the number to find the root of
 * @param exp the degree of the root
 * @return the n-th root of the base 
 */
double mat_root(const double base, const double exp);

/**
 * @brief Calculates the factorial of a number
 * @param a the number to calculate the factorial for 
 * @return the factorial of a 
 */
double mat_fac(const double a);

/**
 * @brief Calculates the remainder of a division
 * @param a the dividend
 * @param b the divisor
 * @return the remainder of a divided by b 
 */
double mat_mod(const double a, const double b);

#endif
