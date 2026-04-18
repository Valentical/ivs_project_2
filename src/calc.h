/**
 * @file calc.h
 * @author Jiří Švec (xsvecji00)
 * @brief The core of calculator - header
 */

#pragma once

#include <string>
#include "../matlib.h"

/**
 * @brief Calculator display states.
 *
 * - ENTERING_NUMBER: User is typing a number.
 * - SHOWING_RESULT: Calculator is showing the result of an operation.
 */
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

    std::string display_result = "0";
    std::string display_number = "";

    unsigned char precision = 15;

    void action(char input);
    void enter_number(char input);
    std::string format_double(double result);
    void operation(char input);
    void apply_operation();
    void unary_operation(char op);
    void negate();
    void backspace();
    void clear();
};