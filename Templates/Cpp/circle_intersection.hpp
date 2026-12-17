#pragma once

#include <cmath>
#include <utility>

namespace geometry {

inline long double x_minus_sin(long double x) {
    if (x >= 1.0L) return x - std::sin(x);

    const long double xx = x * x;
    long double term = x * xx / 6.0L;
    long double sum = term;
    for (int k = 2; k < 40; ++k) {
        term *= -xx / (static_cast<long double>(2 * k) * (2 * k + 1));
        sum += term;
        if (std::fabs(term) < 1e-30L * std::fabs(sum)) break;
    }
    return sum;
}

// Coordinates and radii are integer values; their squared differences must fit
// in long long, as in the accepted solution this helper was taken from.
inline long double circle_intersection_area(
    long long x1, long long y1, long long r1,
    long long x2, long long y2, long long r2) {
    if (r1 < r2) std::swap(r1, r2);

    const long long dx = x1 - x2;
    const long long dy = y1 - y2;
    const long long d2 = dx * dx + dy * dy;
    const long long sum_r = r1 + r2;
    const long long dif_r = r1 - r2;

    if (d2 >= sum_r * sum_r) return 0.0L;
    if (d2 <= dif_r * dif_r) {
        return std::acos(-1.0L) * r2 * r2;
    }

    const long double d = std::sqrt(static_cast<long double>(d2));
    const long double n1 = static_cast<long double>(d2 + r1 * r1 - r2 * r2);
    const long double n2 = static_cast<long double>(d2 + r2 * r2 - r1 * r1);

    const long double f1 = static_cast<long double>(sum_r * sum_r - d2) / (sum_r + d);
    const long double f2 = d + dif_r;
    const long double f3 = static_cast<long double>(d2 - dif_r * dif_r) / (d + dif_r);
    const long double f4 = d + sum_r;
    const long double root = std::sqrt(f1 * f2 * f3 * f4);

    const long double a1 = std::atan2(root, n1);
    const long double a2 = std::atan2(root, n2);
    return static_cast<long double>(r1) * r1 / 2 * x_minus_sin(2 * a1)
         + static_cast<long double>(r2) * r2 / 2 * x_minus_sin(2 * a2);
}

}  // namespace geometry
