// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

// <CESL/Math/matrix.h> — fixed N x M matrix with multiplication and transpose
#ifndef CESL_MATH_MATRIX_H_
#define CESL_MATH_MATRIX_H_

#include <CESL/Config.h>
#include <array>
#include <cstddef>
#include <stdexcept>
#include <CESL/String/cppString.h>

namespace CESL {
namespace math {

template <class T, std::size_t Rows, std::size_t Cols>
class Matrix {
public:
    using Row = std::array<T, Cols>;
    Matrix() = default;
    T& operator()(std::size_t r, std::size_t c)
    {
        if (r >= Rows || c >= Cols)
            throw CESL::Index_Out_Of_Range("math: matrix index out of range");
        return m_data[r][c];
    }
    const T& operator()(std::size_t r, std::size_t c) const
    {
        if (r >= Rows || c >= Cols)
            throw CESL::Index_Out_Of_Range("math: matrix index out of range");
        return m_data[r][c];
    }
    static constexpr std::size_t rows() noexcept { return Rows; }
    static constexpr std::size_t cols() noexcept { return Cols; }
    Matrix<T, Cols, Rows> transposed() const
    {
        Matrix<T, Cols, Rows> out;
        for (std::size_t r = 0; r < Rows; ++r)
            for (std::size_t c = 0; c < Cols; ++c)
                out(c, r) = m_data[r][c];
        return out;
    }
    template <std::size_t K>
    Matrix<T, Rows, K> multiply(const Matrix<T, Cols, K>& rhs) const
    {
        Matrix<T, Rows, K> out;
        for (std::size_t r = 0; r < Rows; ++r)
            for (std::size_t c = 0; c < K; ++c)
                for (std::size_t i = 0; i < Cols; ++i)
                    out(r, c) += m_data[r][i] * rhs(i, c);
        return out;
    }
    static Matrix identity() requires (Rows == Cols)
    {
        Matrix out;
        for (std::size_t i = 0; i < Rows; ++i) out(i, i) = T{1};
        return out;
    }
private:
    std::array<Row, Rows> m_data{};
};

} // namespace math
} // namespace CESL

#endif // CESL_MATH_MATRIX_H_
