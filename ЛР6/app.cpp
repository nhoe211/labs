#include "app.hpp"

#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

namespace lab {
namespace {
enum class Choice {
    exit,
    integrate
};
using Function = double (*)(double);
struct resultToPrint {
    const char* name;
    double exact;
    double estimate;
    int n;
};
constexpr int maxPanels = 1 << 20;

[[nodiscard]] double composite(Function f, double a, double b, int n,
                               bool trapezoid) {
    const double h = (b - a) / n;
    double sum = 0;
    if (trapezoid) {
        sum = (f(a) + f(b)) / 2;
        for (int i = 1; i < n; ++i)
            sum += f(a + i * h);
    } else {
        for (int i = 0; i < n; ++i)
            sum += f(a + (i + 0.5) * h);
    }
    return h * sum;
}

[[nodiscard]] double refine(Function f, double a, double b, double eps,
                            bool trapezoid, int& n) {
    if (a == b) {
        n = 1;
        return 0;
    }
    n = 16;
    // Resolve the shortest period in the supplied test functions before
    // refining.
    while (n < maxPanels && std::abs(b - a) / n > 0.025)
        n *= 2;
    double previous = composite(f, a, b, n, trapezoid);
    while (n < maxPanels) {
        n *= 2;
        const double current = composite(f, a, b, n, trapezoid);
        if (!std::isfinite(current))
            break;
        if (std::abs(current - previous) / 3 <= eps)
            return current;
        previous = current;
    }
    return std::numeric_limits<double>::quiet_NaN();
}

[[nodiscard]] double integrationByRectangle(Function f, double a, double b,
                                            double eps, int& n) {
    return refine(f, a, b, eps, false, n);
}

[[nodiscard]] double integrationByTrapezoidal(Function f, double a, double b,
                                              double eps, int& n) {
    return refine(f, a, b, eps, true, n);
}

void printTabl(resultToPrint* rows, int count) {
    std::cout << std::setw(12) << "Function" << std::setw(18)
              << "Exact integral" << std::setw(18) << "Approximation"
              << std::setw(10) << "N" << '\n';
    for (int i = 0; i < count; ++i) {
        const auto& row = rows[i];
        std::cout << std::setw(12) << row.name << std::setw(18) << row.exact
                  << std::setw(18) << row.estimate << std::setw(10) << row.n;
        if (!std::isfinite(row.estimate))
            std::cout << "  tolerance not reached";
        std::cout << '\n';
    }
}

void menu() {
    std::cout << "1 Integrate   0 Exit: ";
}
}  // namespace
int run() {
    const std::array<Function, 4> f{
        {[](double x) { return x; }, [](double x) { return std::sin(22 * x); },
         [](double x) { return x * x * x * x; },
         [](double x) { return std::atan(x); }}
    };
    const std::array<const char*, 4> names{
        {"x", "sin(22x)", "x^4", "atan(x)"}
    };
    const std::array<double, 5> tolerances{
        {0.01, 0.001, 0.0001, 0.00001, 0.000001}
    };
    int command = 0;
    while (menu(), std::cin >> command) {
        switch (static_cast<Choice>(command)) {
            case Choice::exit:
                return 0;
            case Choice::integrate: {
                double a = 0, b = 0;
                std::cout << "Enter a and b: ";
                if (!(std::cin >> a >> b))
                    return 1;
                if (!std::isfinite(a) || !std::isfinite(b) ||
                    !std::isfinite(b - a)) {
                    std::cout << "Invalid limits\n";
                    break;
                }
                const double exactValues[] = {
                    (b * b - a * a) / 2,
                    (std::cos(22 * a) - std::cos(22 * b)) / 22,
                    (std::pow(b, 5) - std::pow(a, 5)) / 5,
                    b * std::atan(b) - a * std::atan(a) -
                        (std::log1p(b * b) - std::log1p(a * a)) / 2};
                const double zeros[4] = {};
                const double* exact = a == b ? zeros : exactValues;
                bool exactValuesFinite = true;
                for (int i = 0; i < 4; ++i)
                    exactValuesFinite =
                        exactValuesFinite && std::isfinite(exact[i]);
                if (!exactValuesFinite) {
                    std::cout
                        << "Integral exceeds the supported numeric range\n";
                    break;
                }
                for (const bool trapezoid : {false, true}) {
                    std::cout
                        << (trapezoid ? "Trapezoid" : "Midpoint rectangles")
                        << '\n';
                    for (const double eps : tolerances) {
                        resultToPrint rows[4]{};
                        for (int i = 0; i < 4; ++i) {
                            int n = 0;
                            const double estimate =
                                trapezoid ? integrationByTrapezoidal(f[i], a, b,
                                                                     eps, n)
                                          : integrationByRectangle(f[i], a, b,
                                                                   eps, n);
                            rows[i] = {names[i], exact[i], estimate, n};
                        }
                        std::cout << "epsilon = " << std::setprecision(10)
                                  << eps << '\n';
                        printTabl(rows, 4);
                    }
                }
                break;
            }
            default:
                std::cout << "Unknown command\n";
        }
    }
    return 0;
}
}  // namespace lab
