/**
 * @file calc.cpp
 * @author Jiří Švec (xsvecji00)
 * @brief The core of calculator
 */

#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <unordered_map>

#include "matlib.h"
#include "calc.h"

using namespace std;

#ifndef QT_BUILD
// ↓ ONLY FOR DEBUGGING ↓ ONLY FOR DEBUGGING ↓ ONLY FOR DEBUGGING ↓ ONLY FOR DEBUGGING ↓
#include <termios.h>
#include <unistd.h>
// ↑ ONLY FOR DEBUGGING ↑ ONLY FOR DEBUGGING ↑ ONLY FOR DEBUGGING ↑ ONLY FOR DEBUGGING ↑
#endif

/**
 * @brief Applies the last operation to the current result.
 *
 * Updates calculator's result by applying the operation
 * stored in last_operation to the current_number.
 * If no operation is set, the current_number becomes the result.
 */
void Calculator::apply_operation() {
    previous_operation = last_operation;
    last_operand_number = current_number;

    switch (last_operation) {
        case '+':
            result = mat_add(result, current_number);
            break;
        case '-':
            result = mat_sub(result, current_number);
            break;
        case '*':
            result = mat_mul(result, current_number);
            break;
        case '/':
            result = mat_div(result, current_number);
            break;
        case 'p': case '^':
            result = mat_pow(result, current_number);
            break;
        case 'r':
            result = mat_root(result, current_number);
            break;
        case '!':
            result = mat_fac(current_number);
            break;
        case 'm': case '%':
            result = mat_mod(result, current_number);
            break;
        case '=':
            result = current_number;
            break;
        default:
            result = current_number;
            break;
    }
}

/**
 * @brief Add a digit or decimal point to current number.
 *
 * If calculator is showing result, clear it first.
 * Updates display_number and current_number.
 *
 * @param input Digit '0'-'9' or decimal '.'/','.
 */
void Calculator::enter_number(char input) {
    if (display_number.size() > DISPLAY_LENGHT)
        return;
    if (state == SHOWING_RESULT) {
        if (display_number != "-0")
            display_number = "";
        state = ENTERING_NUMBER;
    }

    if (input == '.' || input == ',')
        input = ',';
    if (has_new_number && input == ',' && dot_used)
        return;
    if (!has_new_number)
        dot_used = false;
    if (input == ',') {
        dot_used = true;
        if (!has_new_number)
            display_number += '0';
    }

    if ((display_number == "0" || display_number == "-0" ) && input != ',')
        if (display_number == "-0") {
            display_number.pop_back();
            display_number.push_back(input);
        }
        else
            display_number = input;

    else
        display_number += input;

    has_new_number = true;

    std::replace(display_number.begin(), display_number.end(), ',', '.');

    if (!display_number.empty()) {
        current_number = stod(display_number);
    }
    std::replace(display_number.begin(), display_number.end(), '.', ',');
}

/**
 * @brief Adds thousand separators (spaces) to the integer part of a number string.
 *
 * @param formatted Number string, possibly with comma as decimal separator.
 * @return Formatted string with spaces every 3 digits in the integer part.
 */
static std::string addThousandsSeparator(const std::string &formatted) {
    int dotPos = formatted.find(',');
    std::string intPart = (dotPos == -1) ? formatted : formatted.substr(0, dotPos);
    std::string decPart = (dotPos == -1) ? "" : formatted.substr(dotPos);

    bool negative = !intPart.empty() && intPart[0] == '-';
    if (negative) intPart.erase(0, 1);

    for (int i = (int)intPart.length() - 3; i > 0; i -= 3)
        intPart.insert(i, " ");

    if (negative) intPart.insert(0, "-");

    return intPart + decPart;
}

/**
 * @brief Convert double to formatted string.
 *
 * Uses fixed or scientific notation depending on number size.
 * Removes redundant zeros for fixed notation.
 *
 * @param result Number to format.
 * @return Formatted string.
 */
std::string Calculator::format_double(double result) {
    std::ostringstream oss;
    std::string formatted;

    double abs_val = fabs(result);
    bool use_scientific = (abs_val >= SCIENCE_UPPER_THRESHOLD) ||
                          (abs_val > 0 && abs_val < SCIENCE_LOWER_THRESHOLD);

    if (use_scientific) {
        oss << std::scientific << std::setprecision(SCIENCE_PRECISION) << result;
    } else {
        oss << std::fixed << std::setprecision(FIXED_PRECISION) << result;
    }

    formatted = oss.str();

    std::replace(formatted.begin(), formatted.end(), '.', ',');

    if (!use_scientific) {
        while (!formatted.empty() && formatted.back() == '0') {
            formatted.pop_back();
        }
        if (!formatted.empty() && formatted.back() == ',') {
            formatted.pop_back();
        }
    }

    return addThousandsSeparator(formatted);
}

/**
 * @brief Apply binary operation.
 *
 * If new number entered, first update result using last operation.
 * Updates display_result, display_number, and current_number.
 *
 * @param input Operation character.
 */
void Calculator::operation(char input) {
    if (has_new_number) {
        apply_operation();
        has_new_number = false;
    }

    last_operation = input;

    state = SHOWING_RESULT;
    display_result = format_double(result);
    if (last_operation == 'r') {
        display_result.insert(0, "ʸ√ ");
    }
    else {
        display_result.push_back(' ');
        std::string operation_string = "";
        if (last_operation == '/')
            operation_string = "÷";
        else if (last_operation == '*')
            operation_string = "×";
         
        if (operation_string != "")
            display_result += operation_string;
        else
            display_result.push_back(last_operation);
    }
    current_number = 0;
    display_number = "";
}

/**
 * @brief Apply unary operation to result.
 *
 * Supports factorial '!' and repeat '='.
 * Updates display_number and sets state to SHOWING_RESULT.
 *
 * @param op Unary operation character.
 */
void Calculator::unary_operation(char op) {
    if (has_new_number) {
        apply_operation();
        has_new_number = false;
    }
    else if (!has_new_number && op == '=') {
        if (last_operation == '=') {
            current_number = last_operand_number;
            last_operation = previous_operation;
            has_new_number = true;
            operation('=');
        }
        else {
            current_number = 0;
            apply_operation();
        }    
    }


    if (op == '!') {
        last_operation = '='; 
        result = mat_fac(result);
        previous_operation = 0;
        last_operand_number = result;
        has_new_number = false;
    }
    else
        last_operation = '=';
    
    display_number = format_double(result);
    state = SHOWING_RESULT;
    //current_number = 0;
    display_result = "";
}

/**
 * @brief Negate current number.
 *
 * If number is positive, make it negative, and vice versa.
 * Updates display_number and current_number.
 */
void Calculator::negate() {
    if (!display_number.empty() && display_number[0] == '-') {
        display_number.erase(0, 1);
    } else {
        display_number.insert(0, 1, '-');
    }

    if (!display_number.empty()) {
        if (display_number == "-")
            display_number.push_back('0');

        std::replace(display_number.begin(), display_number.end(), ',', '.');
        current_number = stod(display_number);
        std::replace(display_number.begin(), display_number.end(), '.', ',');
    }

    has_new_number = true;
}

/**
 * @brief Remove last digit from current number.
 *
 * Updates current_number and display_number.
 * If display becomes empty, current_number is set to 0.
 */
void Calculator::backspace() {
    if (!display_number.empty()) {
        if (display_number.back() == ',')
            dot_used = false;
        display_number.pop_back();
        if (display_number == "-") {
            display_number.pop_back();
        }
        if (!display_number.empty()) {
            std::replace(display_number.begin(), display_number.end(), ',', '.');
            current_number = stod(display_number);
            std::replace(display_number.begin(), display_number.end(), '.', ',');
        } else 
            current_number = 0;
    }
    has_new_number = true;
    state = ENTERING_NUMBER;
}

/**
 * @brief Clear calculator.
 *
 * Resets result, current number, display, and state.
 */
void Calculator::clear() {
    result = 0;
    current_number = 0;
    last_operation = 0;
    dot_used = false;
    display_result = "";
    display_number = "";
    state = ENTERING_NUMBER;
    has_new_number = false;
    previous_operation = 0;
    last_operand_number = 0;
}

/**
 * @brief Write result to memory.
 *
 * @param input Memory key character.
 */
void Calculator::memory_write(char input) {
    input = std::tolower(input);
    mem[input] = result;
}

/**
 * @brief Read value from memory.
 *
 * Updates current_number and display_number.
 *
 * @param input Memory key character.
 */
void Calculator::memory_read(char input) {
    current_number = mem[input];
    display_number = format_double(current_number);
    has_new_number = true;
    state = ENTERING_NUMBER;
}

/**
 * @brief Process single character input.
 *
 * Calls appropriate method based on input:
 * digits, operations, unary, clear, negate, backspace, memory.
 *
 * @param input Character input.
 */
void Calculator::action(char input) {
    try {
        switch (input) {
            // number
            case '0': case '1': case '2': case '3': case '4': case '5':
            case '6': case '7': case '8': case '9': case '.': case ',': // √
                enter_number(input);
                break;

            // operation
            case '+': case '-': case '*': case '/': case 'p': 
            case '^': case 'r': case 'm': case '%':
                operation(input);
                break;

            // unary operation
            case '!': case '=': case '\n':
                if (input == '\n')
                    input = '=';
                unary_operation(input);
                break;

            // clear
            case 'c':
                clear();
                break;

            // negate
            case 'n':
                negate();
                break;

            // backspace 
            case 127:
                backspace();
                break;

            // memory write
            case 'X': case 'Y': case 'Z':
                memory_write(input);
                break;

            // memory read
            case 'x': case 'y': case 'z':
                memory_read(input);
                break;

            // ignore others
            default:
                break;
        }
    }
    catch (const std::exception& e) {
        display_result = e.what(); 
        display_result.push_back('!');
        state = SHOWING_RESULT;

        current_number = 0;
        display_number = "CHYBA!";
        has_new_number = false;
        last_operation = '=';
    }
}

#ifndef QT_BUILD
// ↓ ONLY FOR DEBUGGING ↓ ONLY FOR DEBUGGING ↓ ONLY FOR DEBUGGING ↓ ONLY FOR DEBUGGING ↓
#include <termios.h>
#include <unistd.h>
termios original_term;
void terminal(const string& command, Calculator& calc) {
    if (command == "print_result") {
        cout << "\033[2J\033[H";
        cout << "\n= " << calc.result << endl;
    }
    else if (command == "enable_raw") {
        tcgetattr(STDIN_FILENO, &original_term);
        termios raw = original_term;
        raw.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }
    else if (command == "disable_raw") {
        tcsetattr(STDIN_FILENO, TCSANOW, &original_term);
    }
    else if (command == "clear_char") {
        cout << "\b \b" << flush;
    }
    else if (command == "print_number") {
        cout << calc.display_number << flush;
    }
    else if (command == "read") {
    }
}
Calculator* global_calc = nullptr;
void disable_raw_wrapper() {
    if (global_calc) terminal("disable_raw", *global_calc);
}
void render(Calculator& calc, char last_input) {
    cout << "\033[H\033[J";
    if (calc.last_operation == '=')
        cout << "OPERATION:  " << endl;
    else
        cout << "OPERATION:  " << calc.last_operation << endl;

    cout << "RESULT:  " << calc.display_result << endl;
    cout << "NUMBER:  " << (calc.display_number.empty() ? "0" : calc.display_number) << endl;
    cout << "----------------------" << endl;
    cout << "INPUT:   " << last_input << endl;
    cout << flush;
}
char read_char() {
    char c;
    read(STDIN_FILENO, &c, 1);
    return c;
}
int main() {
    Calculator calc;
    terminal("enable_raw", calc);
    atexit(disable_raw_wrapper);
    global_calc = &calc;
    char input = 0;
    render(calc, ' ');
    while (true) {

        input = read_char();
        if (input == 'q') break;
        calc.action(input);
        render(calc, input);
    }
    return 0;
}
// ↑ ONLY FOR DEBUGGING ↑ ONLY FOR DEBUGGING ↑ ONLY FOR DEBUGGING ↑ ONLY FOR DEBUGGING ↑
#endif