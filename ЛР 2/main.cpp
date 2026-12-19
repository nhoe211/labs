#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

void task1()
{
    int n = 0;
    int m = 0;
    std::cout << "Enter n and m (0 < m < n): ";
    if (!(std::cin >> n >> m) || m <= 0 || m >= n) {
        std::cout << "Invalid input.\n";
        return;
    }

    long long sum = 0;
    for (long long i = 5; i <= n; i += 5) {
        if (i % m != 0) {
            sum += i;
        }
    }
    std::cout << "Sum = " << sum << '\n';
}

void task2()
{
    double a = 0;
    std::cout << "Enter a: ";
    if (!(std::cin >> a)) {
        std::cout << "Invalid input.\n";
        return;
    }

    double product = 1;
    if (a >= 0) {
        for (int i = 2; i <= 8; i += 2) {
            product *= i * i;
        }
        product -= a;
    } else {
        for (int i = 3; i <= 9; i += 3) {
            product *= i - 2;
        }
    }
    std::cout << "S = " << std::setprecision(12) << product << '\n';
}

void task3()
{
    constexpr double epsilon = 1e-6;
    std::cout << std::setw(6) << "x" << std::setw(16) << "Y(x)"
              << std::setw(16) << "S(x)" << std::setw(6) << "N" << '\n';
    for (int step = 0; step <= 5; ++step) {
        const double x = step / 5.0;
        double term = 1;
        double sum = term;
        int n = 0; // The constant term has index zero.
        while (true) {
            const double next = term * (-x * x) / (n + 1);
            if (std::abs(next) < epsilon) {
                break;
            }
            term = next;
            sum += term;
            ++n;
        }

        std::cout << std::fixed << std::setprecision(1) << std::setw(6) << x
                  << std::setprecision(10) << std::setw(16) << std::exp(-x * x)
                  << std::setw(16) << sum << std::setw(6) << n << '\n';
    }
    std::cout << std::defaultfloat;
}

void task4()
{
    int n = 0;
    double x = 0;
    std::cout << "Enter n and x (n >= 1, |x| < 1): ";
    if (!(std::cin >> n >> x) || n < 1 || !(std::abs(x) < 1)) {
        std::cout << "Invalid input.\n";
        return;
    }

    // Use the explicitly listed signs: 1 - x^2/2 + x^3/8 - x^4/24.
    double term = -x * x / 2;
    double sum = 1;
    std::cout << std::setprecision(12);
    for (long long k = 1; k <= n; ++k) {
        sum += term;
        const long long count = k + 1; // Include the constant term.
        if (count == 3 || count == 5 || count == 10) {
            std::cout << "Partial sum (" << count << " terms) = " << sum << '\n';
        }
        term *= (-x / 2) * (static_cast<double>(k) / (k + 1));
        if (term == 0 && count >= 10) {
            break;
        }
    }
    std::cout << "y = " << sum << '\n';
}

int main()
{
    while (true) {
        std::cout << "\n1. Sum\n2. Product\n3. Taylor series\n4. Partial sums\n0. Exit\nChoice: ";
        int choice = 0;
        if (!(std::cin >> choice)) {
            if (std::cin.eof() || std::cin.bad()) return 0;
            std::cout << "Choose a listed option.\n";
        } else if (choice == 0) {
            return 0;
        }
        if (std::cin) {
            switch (choice) {
                case 1: task1(); break;
                case 2: task2(); break;
                case 3: task3(); break;
                case 4: task4(); break;
                default: std::cout << "Choose a listed option.\n";
            }
        }
        if (std::cin.eof() || std::cin.bad()) return 0;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

