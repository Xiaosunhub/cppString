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

// <CESL/Utility/error.h> — error code enumeration and message mapping
#ifndef CESL_UTILITY_ERROR_H_
#define CESL_UTILITY_ERROR_H_

#include <CESL/String/cppString.h>
#include <string>

namespace CESL {
namespace utility {

enum class ErrorCode {
    None = 0,
    InvalidArgument,
    NotFound,
    PermissionDenied,
    Timeout,
    IoError,
    ParseError,
    OutOfRange,
    Internal
};

inline const char* error_name(ErrorCode code) noexcept
{
    switch (code)
    {
        case ErrorCode::None: return "none";
        case ErrorCode::InvalidArgument: return "invalid_argument";
        case ErrorCode::NotFound: return "not_found";
        case ErrorCode::PermissionDenied: return "permission_denied";
        case ErrorCode::Timeout: return "timeout";
        case ErrorCode::IoError: return "io_error";
        case ErrorCode::ParseError: return "parse_error";
        case ErrorCode::OutOfRange: return "out_of_range";
        case ErrorCode::Internal: return "internal";
    }
    return "unknown";
}

class Error {
public:
    Error(ErrorCode code = ErrorCode::None, std::string message = {})
        : m_code(code), m_message(std::move(message)) {}
    ErrorCode code() const noexcept { return m_code; }
    const std::string& message() const noexcept { return m_message; }
    bool ok() const noexcept { return m_code == ErrorCode::None; }
    explicit operator bool() const noexcept { return ok(); }
private:
    ErrorCode m_code;
    std::string m_message;
};

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_ERROR_H_
