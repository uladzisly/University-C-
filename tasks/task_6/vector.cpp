#include <cmath>
#include <cstddef>
#include <ctime>

// Возвращает время в секундах или код ошибки.
extern "C" __declspec(dllexport)
double divide(const double* x, double* y, std::size_t n,
              double k, int repeats) {
    if (k == 0.0) return -1.0;
    if (!std::isfinite(k) || repeats < 1) return -2.0;
    if (n && (!x || !y)) return -2.0;

    const auto start = std::clock();
    for (int r = 0; r < repeats; ++r) {
        for (std::size_t i = 0; i < n; ++i)
            y[i] = x[i] / k;
    }
    const auto end = std::clock();
    if (start == -1 || end == -1) return -3.0;
    return double(end - start) / CLOCKS_PER_SEC;
}
