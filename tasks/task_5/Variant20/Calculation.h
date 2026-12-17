#pragma once
#include <algorithm>
#include <cmath>
#include <stdexcept>

struct Result { double r, s, c; };

// Расчёт отделён от ввода и вывода.
inline Result calculate(double x, double y) {
    if (!std::isfinite(x) || !std::isfinite(y))
        throw std::invalid_argument("Non-finite input");
    if (x <= 0)
        throw std::domain_error("Expected x > 0");

    // Избегаем переполнения квадрата y.
    const double angle = std::abs(y) > 1e154 || x < 1
        ? (y / x) * y : y * y / x;
    if (!std::isfinite(angle))
        throw std::overflow_error("Angle overflow");

    // Учитываем округление вблизи нуля.
    const double d = std::cos(angle);
    if (std::abs(d) < 1e-12)
        throw std::domain_error("Cosine near zero");

    const double r = 1.0 / d;
    // ln(1/x) = -ln(x), без вычисления 1/x.
    const double s = std::cbrt(x - std::log(x));
    return {r, s, std::max(r, s)};
}
