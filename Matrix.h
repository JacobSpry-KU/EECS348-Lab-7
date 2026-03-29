#ifndef MATRIX_H
#define MATRIX_H

#include <vector>
#include <iostream>

class Matrix {
private:
    int rows;
    int cols;
    std::vector<std::vector<int>> matrix;

public:
    Matrix(const std::vector<std::vector<int>>& matrix_arr);

    Matrix operator+(Matrix const& matrix2) const;
    Matrix operator*(Matrix const& matrix2) const;

    void sum_diagonals() const;
    void swap_rows(int row1, int row2);
    void display() const;
};

#endif