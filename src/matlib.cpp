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
        throw std::runtime_error("Division by zero");
    }
    else {
        return a / b;
    }
}

double mat_pow(const double base, const double exp) {
    if (base == 0 && exp < 0) {
        throw std::invalid_argument("Zero base with negative exponent");
    }
    if (base == 0 && exp <= 0) {
        throw std::invalid_argument("Power with zero base and non-positive exponent");
    }
    return pow(base, exp);
}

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

double mat_fac(const double a) {
    if (a < 0 || (fmod(a, 1.0) != 0.0)) {
        throw std::invalid_argument("Factorial requires non-negative integer");
    }
    if (a > 69) {
        throw std::out_of_range("Resutl too large");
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

double mat_mod(const double a, const double b) {
    if (b == 0) {
        throw std::invalid_argument("Modulo by zero");
    }
    
    return fmod(a,b);
}


