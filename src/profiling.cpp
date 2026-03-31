#include<iostream>
#include <iomanip>

int main() {
	double x = 0;
	int n = 0;
	double sum1 = 0;
	double sum2 = 0;
	while (std::cin >> x) {
        n++;
        sum1 += x;
        sum2 += x * x;
    }
	double s = sum1;
	std::cout << std::fixed << std::setprecision(10) << s << std::endl;
	return 0;
}

