/**
 * @file calc.cpp
 * @author Jiří Švec (xsvecji00)
 * @brief The core of calculator
 */

#include <iostream>
#include <string>
#include <termios.h>
#include <unistd.h>
#include <cstdlib>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <algorithm>

#include "matlib.h"

using namespace std;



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

    std::string display_result = "";
    std::string display_number = "";

    unsigned char precision = 10;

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


/**
 * @brief Applies the last operation to the current result.
 *
 * Updates calculator's result by applying the operation
 * stored in last operation to the current number.
 * If no operation is set, the current number becomes the result.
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
 * @brief Add a digit to the current number.
 *
 * If the calculator shows a result, clear it first.
 * Add the input digit to display number.
 * Update current number and set new number is entered.
 *
 * @param input The digit to add ('0'-'9').
 */
void Calculator::enter_number(char input) {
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
 * @brief Convert number in double to string
*
 * Removes zeros from end of number.
 * If number is integer, it removes decimal point.
 *
 * @param result number to convert
 * @return number converted to string
 */
std::string Calculator::format_double(double result) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision) << result;
    display_result = oss.str();

    std::replace(display_result.begin(), display_result.end(), '.', ',');
    while (display_result.back() == '0') {
        display_result.pop_back();
    }
    if (display_result.back() == ',')
        display_result.pop_back();

    return display_result;
}

/**
 * @brief Apply operation to the current number.
 *
 * If a new number was entered, update the result using the last operation.
 * Then set last operation to the new operation.
 * Reset current number and display number.
 * Switch the calculator to SHOWING_RESULT state and update display result.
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
 * @brief Applies a unary operation to the current result.
 *
 * If a new number has been entered, first applies the last binary operation.
 * Then performs the specified unary operation:
 * - '!' computes the factorial of result.
 * - '=' sets last operation to '=' without changing the result.
 *
 * Updates display result, switches to SHOWING_RESULT state,
 * and resets current number to 0.
 *
 * @param
 */
void Calculator::unary_operation(char op) {
    if (has_new_number) {
        apply_operation();
        has_new_number = false;
    }
    else if (!has_new_number && last_operation == '=' && op == '=') {
        current_number = last_operand_number;
        last_operation = previous_operation;
        has_new_number = true;
        operation('=');
    }

    if (op == '!') {
        last_operation = '!';
        last_operand_number = 0;
        result = mat_fac(result);
    }
    else
        last_operation = '=';
    
    display_number = format_double(result);
    state = SHOWING_RESULT;
    current_number = 0;
    display_result = "";
}

/**
 * @brief Negates the current number in the calculator.
 *
 * If current number starts with '-', it removes it (making
 * the number positive). Otherwise, it adds '-' to the beginning (making it negative).
 * Updates the current_number and display_number.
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
 * @brief Removes last digit from the current number.
 *
 * If the display number is not empty, removes its last character.
 * Updates current number. If the display becomes empty,
 * current number is set to 0. Sets that a new number has been entered.
 */
void Calculator::backspace() {
    if (!display_number.empty()) {
        if (display_number.back() == ',')
            dot_used = false;
        display_number.pop_back();
        if (display_number == "-") {
            display_number.pop_back();
        }
        if (!display_number.empty())
            current_number = stod(display_number);
        else 
            current_number = 0;
    }
    has_new_number = true;
}

/**
 * @brief Resets display and memory.
 *
 * Sets result, current number and last operation to zero.
 * Sets display result to "0" and clears display number.
 * Enters state ENTERING_NUMBER.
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
}

/**
 * @brief Processes a single input character and executes the corresponding calculator action.
 *
 * Sends input to appropriate method:
 * - Numbers ('0'-'9') are handled by enter_number()
 * - Operations ('+', '-', '*', '/', etc.) are handled by operation()
 * - '=' or Enter triggers equal()
 * - 'c' clears the calculator
 * - 'n' negates the current number
 * - Backspace (ASCII 127) removes the last digit of the current number
 * Other characters are ignored.
 *
 * @param input The character input from the user.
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

            // ignore others
            default:
                break;
        }
    }
    catch (const std::exception& e) {
        display_number = e.what(); 
        display_number.push_back('!');
        state = SHOWING_RESULT;

        current_number = 0;
        display_result = "ERROR";
        has_new_number = false;
    }
}







// ↓ ONLY FOR DEBUGGING ↓ ONLY FOR DEBUGGING ↓ ONLY FOR DEBUGGING ↓ ONLY FOR DEBUGGING ↓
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