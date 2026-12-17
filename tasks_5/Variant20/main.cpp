#include "Calculation.h"
#include <iostream>
#include <iomanip>

int main() {
    double x, y;
    // При ошибке ввода расчёт не запускается.
    if (!(std::cin >> x >> y)) {
        std::cerr << "Enter two numbers.\n";
        return 1;
    }
    try {
        const Result a = calculate(x, y);
        std::cout << std::setprecision(12)
                  << "R == " << a.r
                  << ", S == " << a.s
                  << "\nC == " << a.c << '\n';
    } catch (const std::exception& e) {
        // Выводим причину ошибки вместо NaN.
        std::cerr << e.what() << '\n';
        return 2;
    }
    return 0;
}
