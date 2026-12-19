#include "roots.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>

namespace roots {
namespace {
enum class Method { exit, iteration, bisection, newton };
constexpr int limit = 10000;
struct Result { double x; int iterations; bool converged; };

void printMenu()
{
    std::cout << "1. Iteration   2. Bisection   3. Newton   0. Exit\nChoice: ";
}

[[nodiscard]] double equation(double x, double c)
{
    return x - c * std::cos(x);
}

[[nodiscard]] Result solve(Method method, double c, double eps, double x, double right)
{
    double leftValue = equation(x, c);
    if (method == Method::bisection) {
        if (!(x < right)) return {x, 0, false};
        const double rightValue = equation(right, c);
        if (std::abs(leftValue) <= eps) return {x, 0, true};
        if (std::abs(rightValue) <= eps) return {right, 0, true};
        if (std::signbit(leftValue) == std::signbit(rightValue))
            return {x, 0, false};
    }
    for (int i = 1; i <= limit; ++i) {
        if (method != Method::bisection && std::abs(equation(x, c)) <= eps)
            return {x, i - 1, true};
        double next = 0;
        switch (method) {
            case Method::iteration:
                next = c * std::cos(x);
                break;
            case Method::newton: {
                const double derivative = 1 + c * std::sin(x);
                if (derivative == 0) return {x, i - 1, false};
                next = x - equation(x, c) / derivative;
                break;
            }
            case Method::bisection:
                next = x * 0.5 + right * 0.5;
                break;
            default:
                return {x, 0, false};
        }
        if (!std::isfinite(next)) return {x, i - 1, false};
        const double value = equation(next, c);
        if (std::abs(value) <= eps) return {next, i, true};
        if (next == x || (method == Method::bisection && next == right))
            return {next, i, false};
        if (method == Method::bisection && std::signbit(value) != std::signbit(leftValue)) {
            right = next;
        } else {
            x = next;
            leftValue = value;
        }
    }
    return {x, limit, false};
}
}

void run()
{
    int choice = 0;
    while (true) {
        printMenu();
        if (!(std::cin >> choice) || choice == 0) return;
        if (choice < 1 || choice > 3) {
            std::cout << "Unknown method.\n";
            continue;
        }
        const auto method = static_cast<Method>(choice);
        double c = 0, eps = 0, x = 0, right = 0;
        std::cout << (method == Method::bisection ? "Enter c, epsilon, left, right: "
                                                  : "Enter c, epsilon, x0: ");
        if (!(std::cin >> c >> eps >> x) || (method == Method::bisection && !(std::cin >> right)))
            return;
        if (!(eps > 0) || !std::isfinite(eps) || !std::isfinite(c) ||
            !std::isfinite(x) || !std::isfinite(right)) {
            std::cout << "Invalid parameters.\n";
            continue;
        }
        const Result result = solve(method, c, eps, x, right);
        if (result.converged)
            std::cout << std::setprecision(15) << "x = " << result.x
                      << ", residual = " << std::abs(equation(result.x, c));
        else
            std::cout << "No convergence or invalid bracket";
        std::cout << ", N = " << result.iterations << '\n';
    }
}
}
