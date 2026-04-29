/**
 * @file matlib.h
 * @author Simon Manasek (xmanass00)
 * @brief Header file for mathematical library
 */

#ifndef MATLIB_H
#define MATLIB_H
#include <cmath>
#include <stdexcept>

double mat_add(const double a, const double b); 

double mat_sub(const double a, const double b);

double mat_mul(const double a, const double b);

double mat_div(const double a, const double b);

double mat_pow(const double base, const double exp);

double mat_root(const double base, const double exp);

double mat_fac(const double a);

double mat_mod(const double a, const double b);

#endif
