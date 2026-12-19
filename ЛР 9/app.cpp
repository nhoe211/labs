#include "app.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

namespace lab {
namespace {
enum class Choice {
    exit,
    invert,
    solve
};
using Matrix = std::vector<std::vector<double>>;

[[nodiscard]] Matrix inverse(const Matrix& a, int n) {
    Matrix x(n, std::vector<double>(2 * n));
    std::vector<double> scale(n);
    const double tolerance = std::numeric_limits<double>::epsilon() * n;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            x[i][j] = a[i][j];
            scale[i] = std::max(scale[i], std::abs(a[i][j]));
        }
        if (scale[i] == 0)
            return {};
        x[i][n + i] = 1;
    }
    for (int k = 0; k < n; ++k) {
        int pivot = k;
        for (int i = k + 1; i < n; ++i)
            if (std::abs(x[i][k]) / scale[i] >
                std::abs(x[pivot][k]) / scale[pivot])
                pivot = i;
        if (!std::isfinite(x[pivot][k]) ||
            std::abs(x[pivot][k]) / scale[pivot] <= tolerance)
            return {};
        x[k].swap(x[pivot]);
        std::swap(scale[k], scale[pivot]);
        const double divisor = x[k][k];
        for (auto& v : x[k])
            v /= divisor;
        for (int i = 0; i < n; ++i) {
            if (i == k)
                continue;
            const double factor = x[i][k];
            for (int j = 0; j < 2 * n; ++j)
                x[i][j] -= factor * x[k][j];
        }
    }
    for (auto& row : x) {
        row.erase(row.begin(), row.begin() + n);
        for (const double v : row)
            if (!std::isfinite(v))
                return {};
    }
    return x;
}

void menu() {
    std::cout << "1 Invert   2 Solve Ax=b   0 Exit: ";
}
}  // namespace
int run() {
    int command = 0;
    std::cout << std::setprecision(10);
    while (menu(), std::cin >> command) {
        const auto choice = static_cast<Choice>(command);
        if (choice == Choice::exit)
            return 0;
        if (choice != Choice::invert && choice != Choice::solve)
            continue;
        int n = 0;
        std::cout << "Order (1..200): ";
        if (!(std::cin >> n))
            return 1;
        if (n < 1 || n > 200) {
            std::cout << "Invalid order\n";
            continue;
        }
        Matrix a(n, std::vector<double>(n));
        std::cout << "Enter A row by row: ";
        for (auto& row : a)
            for (auto& v : row)
                if (!(std::cin >> v) || !std::isfinite(v))
                    return 1;
        std::vector<double> b(n);
        if (choice == Choice::solve) {
            std::cout << "Enter b: ";
            for (auto& v : b)
                if (!(std::cin >> v) || !std::isfinite(v))
                    return 1;
        }
        const auto inv = inverse(a, n);
        if (inv.empty()) {
            std::cout << "Inverse does not exist in working precision\n";
            continue;
        }
        for (const auto& row : inv) {
            if (choice == Choice::solve) {
                double value = 0;
                for (int j = 0; j < n; ++j)
                    value += row[j] * b[j];
                std::cout << value << ' ';
            } else {
                for (const double x : row)
                    std::cout << ' ' << std::setw(15) << x;
                std::cout << '\n';
            }
        }
        if (choice == Choice::solve)
            std::cout << '\n';
    }
    return 0;
}
}  // namespace lab
