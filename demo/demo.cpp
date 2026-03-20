#include <iostream>
#include <string>
#include <termios.h>
#include <unistd.h>
#include <cstdlib>

using namespace std;

char read_char(char &last_char) {
    if (last_char != 0) {
        char tmp = last_char;
        last_char = 0;
        return tmp;
    }

    char c;
    read(STDIN_FILENO, &c, 1);
    return c;
}

bool read_number(char &last_char, double &number, char &operation) {
    string cislo;
    char znak;
    bool dot_used = false;

    while (true) {
        znak = read_char(last_char);

        // BACKSPACE
        if ((znak == 127 || znak == '\b')) {
            if (!cislo.empty()) {
                if (cislo.back() == '.')
                    dot_used = false;

                cislo.pop_back();
                cout << "\b \b" << flush;
            }
            continue;
        }       

        // desetinná tečka
        if ((znak == ',' || znak == '.') && !dot_used) {
            dot_used = true;
            cislo += '.';
            cout << znak << flush;
        }
        // čísla
        else if (znak >= '0' && znak <= '9') {
            cislo += znak;
            cout << znak << flush;
        }
        // jiný znak = operace
        else {
            operation = znak;
            break;
        }
    }

    if (cislo.empty()) return false;

    number = stod(cislo);
    return true;
}

double add(double a, double b) {
    return a + b;
}

double substract(double a, double b) {
    return a - b;
}

double fact(int n) {
    if (n <= 1) return 1;
    return n * fact(n - 1);
}

char read_operation(char &last_char) {
    return read_char(last_char);
}

// RAW MODE

termios original_term;

void enable_raw_mode() {
    tcgetattr(STDIN_FILENO, &original_term);

    termios raw = original_term;
    raw.c_lflag &= ~(ICANON | ECHO);

    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

void disable_raw_mode() {
    tcsetattr(STDIN_FILENO, TCSANOW, &original_term);
}

int main() {
    enable_raw_mode();
    atexit(disable_raw_mode);

    char last_char = 0;

    double b;
    char op;

    if (!read_number(last_char, b, op)) {
        cout << "\nChyba vstupu\n";
        return 1;
    }

    double vysledek = b;

    cout << "\033[2J\033[H";
    cout << "\n= " << vysledek << endl;

    while (true) {
        char operation = op;

        if (operation == '+') {
            double b;
            if (read_number(last_char, b, op)) {
                vysledek = add(vysledek, b);
            } else {
                continue;
            }
        }
        else if (operation == '-') {
            double b;
            if (read_number(last_char, b, op)) {
                vysledek = substract(vysledek, b);
            } else {
                continue;
            }
        }
        else if (operation == '!') {
            vysledek = fact((int)vysledek);
            op = read_operation(last_char);
        }
        else if (operation == '=' || operation == '\n') {
            last_char = '0';
            op = read_operation(last_char);
            continue;
        }
        else {
            op = read_operation(last_char);
            continue;
        }

        cout << "\033[2J\033[H";
        cout << "\n= " << vysledek << endl;
    }

    return 0;
}