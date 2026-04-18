#include<iostream>
#include <iomanip>
#include "../src/matlib.h"

int main() {
	double x = 0;
	int n = 0;
	double sum1 = 0;
	double sum2 = 0;
	while (std::cin >> x) {
		n = mat_add(n, 1);
		sum1 = mat_add(sum1, x);
		sum2 = mat_add(sum2, mat_pow(x, 2));
    }
	double sum_of_squares = mat_div(sum1, n);
	double s = mat_root(mat_div(mat_sub(sum2 ,mat_mul(n, mat_pow(sum_of_squares, 2))) ,mat_sub(n, 1)) ,2);
	std::cout << std::fixed << std::setprecision(10) << s << std::endl;
	return 0;
}
