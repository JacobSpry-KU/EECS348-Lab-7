#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <string>
#include "Matrix.h"

std::vector<std::vector<int>> read_matrix_from_file(const std::string& filename);


int main() {
    try {
        std::vector<std::vector<int>> matrix1_data = read_matrix_from_file("matrix-data1.txt");

        Matrix matrix1(matrix1_data);
        std::cout << "\nMatrix loaded from file \"matrix-data1.txt\", aka Matrix1:\n";
        matrix1.display();

        std::vector<std::vector<int>> matrix2_data = read_matrix_from_file("matrix-data2.txt");

        Matrix matrix2(matrix2_data);
        std::cout << "\nMatrix loaded from file \"matrix-data2.txt\", aka Matrix2:\n";
        matrix2.display();

        std::cout << "\nTest 1 - Adding Matrix1 & Matrix 2.\nIf successful, all entries will be 17:" << std::endl;
        Matrix add_result = matrix1 + matrix2;
        
        std::vector<std::vector<int>> mult_correct_result = {
            {80, 70, 60, 50},
            {240, 214, 188, 162},
            {400, 358, 316, 274},
            {560, 502, 444, 386}
        };
        Matrix mult_correct_result_matrix(mult_correct_result);
        std::cout << "\nTest 2 - Multiplying Matrix1 & Matrix2.\nIf successful, the resulting matrix will be the same as this matrix -" << std::endl;
        mult_correct_result_matrix.display();
        std::cout << "\nResult:" << std::endl;
        Matrix mult_result = matrix1 * matrix2;

        std::cout << "\nTest 3 - Summing the main and secondary diagonal of Matrix1.\nIf successful, both sums will be 34:" << std::endl;
        matrix1.sum_diagonals();

        std::vector<std::vector<int>> swap_correct_result = {
            {13, 14, 15, 16},
            {5, 6, 7, 8},
            {9, 10, 11, 12},
            {1, 2, 3, 4}
        };
        Matrix swap_correct_result_matrix = Matrix(swap_correct_result);
        std::cout << "\nTest 4 - Swapping row 1 and row 4 in Matrix1.\nIf successful, the resulting matrix will be the same as this matrix -" << std::endl;
        swap_correct_result_matrix.display();
        std::cout << "\nResult:" << std::endl;
        matrix1.swap_rows(1, 4);

        std::cout << "\nAll matrices printed to terminal have been displayed using the display() function in the Matrix class." << std::endl;

    } catch (const std::exception& error) {
        std::cerr << error.what() << std::endl;
    }

    return 0;
}

std::vector<std::vector<int>> read_matrix_from_file(const std::string& filename) {
    std::ifstream file(filename);

    if (!file) {
        throw std::runtime_error("Could not open file " + filename);
    }

    std::vector<std::vector<int>> data;
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::vector<int> row;
        int value;

        while (ss >> value) {
            row.push_back(value);
        }

        if (!row.empty()) {
            data.push_back(row);
        }
    }

    return data;
}