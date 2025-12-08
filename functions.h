#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <cmath>

// Функция, корни которой ищем
inline double f(double x, double A, double B) {
    return x * x + A * x + B;
}

// Поиск корня на интервале методом бисекции
inline bool find_root_on_interval(double a, double b, double A, double B,
    double epsilon, double* root) {
    double fa = f(a, A, B);
    double fb = f(b, A, B);

    if (fa * fb > 0) {
        return false;
    }

    double left = a;
    double right = b;
    double mid;

    for (int i = 0; i < 100; i++) {
        mid = (left + right) / 2.0;
        double fmid = f(mid, A, B);

        if (fabs(fmid) < epsilon) {
            *root = mid;
            return true;
        }

        if (fa * fmid < 0) {
            right = mid;
            fb = fmid;
        }
        else {
            left = mid;
            fa = fmid;
        }

        if (fabs(right - left) < epsilon) {
            *root = mid;
            return true;
        }
    }

    *root = mid;
    return true;
}

#endif 