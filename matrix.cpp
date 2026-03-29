#include "Matrix.h"
#include <stdexcept>

Matrix::Matrix(const std::vector<std::vector<int>>& matrix_arr) 
    :   rows(matrix_arr.size()),
        cols(matrix_arr[0].size()),
        matrix(matrix_arr) 
{
    if (matrix_arr.empty() || matrix_arr[0].empty()) {
        throw std::invalid_argument("Matrix can't be empty.");
    }
}

Matrix Matrix::operator+(Matrix const& matrix2) const {
    if (rows != matrix2.rows || cols != matrix2.cols) {
        throw std::invalid_argument("Matrix dimensions must be the same for addition");
    } 

    std::vector<std::vector<int>> result(rows, std::vector<int>(cols));

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            result[r][c] = matrix[r][c] + matrix2.matrix[r][c];
        }
    }
    
    Matrix result_matrix(result);
    result_matrix.display();
    return result_matrix;
}

Matrix Matrix::operator*(Matrix const& matrix2) const {
    if (cols != matrix2.rows) {
        throw std::invalid_argument("Matrix 1 number of rows must be the same as Matrix 2 number of columns");
    }

    std::vector<std::vector<int>> result(rows, std::vector<int>(matrix2.cols, 0));

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < matrix2.cols; c++) {
            for (int k = 0; k < cols; k++) {
                result[r][c] += matrix [r][k] * matrix2.matrix[k][c];
            }
        }
    }
    
    Matrix result_matrix(result);
    result_matrix.display();
    return result_matrix;
}

void Matrix::sum_diagonals() const {
    if (rows != cols) {
        throw std::invalid_argument("Matrix must be square for a diagonal sum");
    }

    int main_sum = 0;
    int secondary_sum = 0;

    for (int i = 0; i < rows; i++) {
        main_sum += matrix[i][i];
        secondary_sum += matrix[i][cols - 1 - i];
    }

    std::cout << "Main diagonal sum: " << main_sum << std::endl;
    std::cout << "Secondary diagonal sum: " << secondary_sum << std::endl;
}

void Matrix::swap_rows(int row1, int row2) {
    if (row1 < 1 || row1 > rows || row2 < 1 || row2 > rows) {
        throw std::invalid_argument("Row indices are out of range");
    }

    std::swap(matrix[row1 - 1], matrix[row2 - 1]);
    display();
}

void Matrix::display() const {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            std::cout << matrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
}