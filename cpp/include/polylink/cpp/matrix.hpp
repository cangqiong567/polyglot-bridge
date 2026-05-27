#ifndef POLYLINK_CPP_MATRIX_HPP
#define POLYLINK_CPP_MATRIX_HPP

#include <compute/compute.h>
#include <memory>
#include <stdexcept>
#include <cstring>
#include <type_traits>
#include <iostream>

namespace polylink::cpp {

/**
 * RAII wrapper around pl_matrix_t with operator overloading.
 *
 * Demonstrates: templates, RAII, operator overloading, chaining.
 */
template <typename T = float>
class Matrix {
    static_assert(std::is_floating_point_v<T>, "Matrix<T>: T must be floating point");

    pl_matrix_t mat_{nullptr, 0, 0};

    void release() noexcept {
        if (mat_.data) {
            pl_matrix_destroy(&mat_);
            mat_ = {nullptr, 0, 0};
        }
    }

public:
    Matrix() = default;

    Matrix(int rows, int cols) {
        pl_matrix_t tmp{nullptr, 0, 0};
        auto err = pl_matrix_create(&tmp, rows, cols);
        if (err != PL_OK)
            throw std::runtime_error("Matrix::create failed");
        mat_ = tmp;
    }

    ~Matrix() { release(); }

    // Move
    Matrix(Matrix&& other) noexcept : mat_(other.mat_) {
        other.mat_ = {nullptr, 0, 0};
    }
    Matrix& operator=(Matrix&& other) noexcept {
        if (this != &other) {
            release();
            mat_ = other.mat_;
            other.mat_ = {nullptr, 0, 0};
        }
        return *this;
    }

    // Copy (deep)
    Matrix(const Matrix& other) : Matrix(other.rows(), other.cols()) {
        std::memcpy(mat_.data, other.mat_.data, rows() * cols() * sizeof(float));
    }
    Matrix& operator=(const Matrix& other) {
        if (this != &other) {
            Matrix tmp(other);
            *this = std::move(tmp);
        }
        return *this;
    }

    // Access
    int rows() const noexcept { return mat_.rows; }
    int cols() const noexcept { return mat_.cols; }
    int size() const noexcept { return rows() * cols(); }
    T* data() noexcept { return mat_.data; }
    const T* data() const noexcept { return mat_.data; }

    T& operator()(int i, int j) {
        return mat_.data[i * cols() + j];
    }
    const T& operator()(int i, int j) const {
        return mat_.data[i * cols() + j];
    }

    // Fill
    void fill(T val) {
        pl_matrix_fill(&mat_, static_cast<float>(val));
    }

    // Arithmetic operators
    Matrix operator+(const Matrix& b) const {
        Matrix out(rows(), cols());
        auto err = pl_matrix_add(&mat_, &b.mat_, &out.mat_);
        if (err != PL_OK)
            throw std::runtime_error("Matrix::add failed");
        return out;
    }

    Matrix operator-(const Matrix& b) const {
        Matrix out(rows(), cols());
        auto err = pl_matrix_sub(&mat_, &b.mat_, &out.mat_);
        if (err != PL_OK)
            throw std::runtime_error("Matrix::sub failed");
        return out;
    }

    Matrix operator*(const Matrix& b) const {
        Matrix out(rows(), b.cols());
        auto err = pl_matrix_mul(&mat_, &b.mat_, &out.mat_);
        if (err != PL_OK)
            throw std::runtime_error("Matrix::mul failed");
        return out;
    }

    // Hadamard (element-wise) product
    Matrix hadamard(const Matrix& b) const {
        Matrix out(rows(), cols());
        auto err = pl_matrix_hadamard(&mat_, &b.mat_, &out.mat_);
        if (err != PL_OK)
            throw std::runtime_error("Matrix::hadamard failed");
        return out;
    }

    // Transpose (returns new matrix)
    Matrix transpose() const {
        Matrix out(cols(), rows());
        auto err = pl_matrix_transpose(&mat_, &out.mat_);
        if (err != PL_OK)
            throw std::runtime_error("Matrix::transpose failed");
        return out;
    }

    // Scalar operations
    T trace() const {
        float val;
        auto err = pl_matrix_trace(&mat_, &val);
        if (err != PL_OK)
            throw std::runtime_error("Matrix::trace failed");
        return static_cast<T>(val);
    }

    T determinant() const {
        float val;
        auto err = pl_matrix_determinant(&mat_, &val);
        if (err != PL_OK)
            throw std::runtime_error("Matrix::determinant failed");
        return static_cast<T>(val);
    }

    Matrix inverse() const {
        Matrix out(rows(), cols());
        auto err = pl_matrix_inverse(&mat_, &out.mat_);
        if (err != PL_OK)
            throw std::runtime_error("Matrix::inverse failed");
        return out;
    }

    // Print
    void print(const char* name = nullptr) const {
        if (name) std::cout << name << " =\n";
        for (int i = 0; i < rows(); ++i) {
            for (int j = 0; j < cols(); ++j)
                std::cout << (*this)(i, j) << "\t";
            std::cout << "\n";
        }
    }
};

} // namespace polylink::cpp

#endif // POLYLINK_CPP_MATRIX_HPP
