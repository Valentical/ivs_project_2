/**
 * @file calc.h
 * @author Jiří Švec (xsvecji00)
 * @brief The core of calculator - header
 */

#pragma once

#include <string>
#include "../matlib.h"
#include <unordered_map>
#include "matlib.h"

enum State {
    ENTERING_NUMBER,
    SHOWING_RESULT,
};

class Calculator {
public:
    double result = 0;
    double current_number = 0;
    double last_operand_number = 0;
    bool dot_used = false;

    char last_operation = 0;
    char previous_operation = 0;

    bool has_new_number = false;
    State state = ENTERING_NUMBER;

    std::string display_result = "";
    std::string display_number = "";
    const double SCIENCE_UPPER_THRESHOLD = 1e10;
    const double SCIENCE_LOWER_THRESHOLD = 1e-6;
    const unsigned char SCIENCE_PRECISION = 6;
    const unsigned char FIXED_PRECISION = 10;
    const unsigned char DISPLAY_LENGHT = 12;

    std::unordered_map<char, double> mem;

    void action(char input);
    void enter_number(char input);
    std::string format_double(double result);
    void operation(char input);
    void apply_operation();
    void unary_operation(char op);
    void negate();
    void backspace();
    void clear();
    void memory_write(char input);
    void memory_read(char input);
};