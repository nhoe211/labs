#include "app.hpp"

#include <iostream>
#include <memory>
#include <vector>

#include "matrix_print.hpp"

namespace lab {
namespace {
enum class Choice {
    exit,
    dynamic,
    fixed
};
using Row = std::unique_ptr<double[]>;

std::vector<Row> allocate(int rows, int columns) {
    std::vector<Row> matrix;
    for (int i = 0; i < rows; ++i)
        matrix.push_back(std::make_unique<double[]>(columns));
    return matrix;
}

void fill(const std::vector<Row>& matrix, int rows, int columns) {
    for (int i = 0; i < rows; ++i) {
        double value = 1;
        for (int j = 0; j < columns; ++j) {
            for (int k = 0; k <= i; ++k)
                value /= (j + 1);
            matrix[i][j] =
                (i == j) ? 1 : (i > j && (i + 1) % 2 != 0 ? -value : value);
        }
    }
}

void release(std::vector<Row>& matrix) {
    matrix.clear();
}

void fixedMatrix() {
    double matrix[10][10]{};
    const double* pointers[10]{};
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j)
            matrix[i][j] = 10 * i + j;
        pointers[i] = matrix[i];
    }
    printMatrix(pointers, 10, 10, 0, false);
    std::cout << static_cast<const void*>(matrix) << ' '
              << static_cast<const void*>(matrix[0]) << ' '
              << static_cast<const void*>(matrix[2]) << '\n';
    std::cout << matrix[0][0] << ' ' << **matrix << ' ' << *matrix[0] << '\n';
    std::cout << *(*(matrix + 1)) << ' ' << *pointers[1] << '\n';
    std::cout << *(matrix[0] + 1) << ' ' << *(*matrix + 1) << '\n';
    std::cout << "Access to column 20 is out of bounds; row 2 column 0: "
              << *matrix[2] << '\n';
}

void menu() {
    std::cout << "1 Dynamic matrix   2 Static matrix   0 Exit: ";
}
}  // namespace
int run() {
    int command = 0;
    while (menu(), std::cin >> command) {
        switch (static_cast<Choice>(command)) {
            case Choice::exit:
                return 0;
            case Choice::dynamic: {
                int rows = 0, columns = 0, precision = 0, scientific = 0;
                std::cout << "Rows, columns, precision, scientific (0/1): ";
                if (!(std::cin >> rows >> columns >> precision >> scientific))
                    return 1;
                if (rows < 1 || rows > 100 || columns < 1 || columns > 100 ||
                    precision < 0 || precision > 12 ||
                    (scientific != 0 && scientific != 1)) {
                    std::cout << "Invalid parameters\n";
                    break;
                }
                auto matrix = allocate(rows, columns);
                fill(matrix, rows, columns);
                std::vector<const double*> pointers;
                for (const auto& row : matrix)
                    pointers.push_back(row.get());
                printMatrix(pointers.data(), rows, columns, precision,
                            scientific == 1);
                release(matrix);
                break;
            }
            case Choice::fixed:
                fixedMatrix();
                break;
            default:
                std::cout << "Unknown command\n";
        }
    }
    return 0;
}
}  // namespace lab
