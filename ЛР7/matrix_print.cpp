#include "matrix_print.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>

namespace lab {
void printMatrix(const double* const* a, int rows, int cols, int precision,
                 bool scientific) {
    const auto flags = std::cout.flags();
    const auto previous = std::cout.precision();
    const int width = precision + 9;
    const int fit = 80 / width;
    std::cout << (scientific ? std::scientific : std::fixed)
              << std::setprecision(precision);
    for (int first = 0; first < cols; first += fit) {
        if (first)
            std::cout << '\n';
        for (int i = 0; i < rows; ++i) {
            for (int j = first; j < std::min(cols, first + fit); ++j)
                std::cout << std::setw(width) << a[i][j];
            std::cout << '\n';
        }
    }
    std::cout.flags(flags);
    std::cout.precision(previous);
}
}  // namespace lab
