#include "matlib.h"

double mat_add(const double a, const double b) {
    return a + b;
}

double mat_sub(const double a, const double b) {
    return a - b;
}

double mat_mul(const double a, const double b) {
    return a * b;
}

double mat_div(const double a, const double b) {
    if (b == 0) {
        throw std::runtime_error
    }
    else {
        return a / b;
    }
}

double mat_pow(const double base, const double exp) {
    return pow(base, exp);
}

double mat_root(const double base, const double exp) {
    if (base < 0 && exp % 2 == 0) {
        throw std::invalid_argument;
    }
    return pow(base, 1/exp);
}

double mat_fac(const double a) {
    if (a < 0) {
        throw std::invalid_argument;
    }
    if (fmod(a, 1.0) != 0.0) {
        throw std::invalid_argument;
    }
    if (a > 69) {
        throw std::out_of_range;
    }

    if (a == 1 || a == 0) {
        return 1;
    }

    if (a > 1) {
        return a * fact(a - 1);
    }
    else {
        return 0;
    }
}

double mat_mod(const double a, const double b) {
    if (b == 0) {
        return std::invalid_argument;
    }
    
    return fmod(a,b);
}


