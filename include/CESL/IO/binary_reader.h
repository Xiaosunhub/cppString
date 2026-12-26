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

// <CESL/IO/binary_reader.h> — little/big-endian binary reader with bounds checking
#ifndef CESL_IO_BINARY_READER_H_
#define CESL_IO_BINARY_READER_H_

#include <CESL/Config.h>
#include <string>
#include <cstdint>
#include <cstring>
#include <vector>
#include <CESL/String/cppString.h>

namespace CESL {
namespace io {

class BinaryReader {
public:
    explicit BinaryReader(const std::string& data, bool little_endian = true)
        : m_data(data), m_le(little_endian) {}

    std::size_t remaining() const noexcept { return m_data.size() - m_cursor; }
    std::size_t tell() const noexcept { return m_cursor; }
    void seek(std::size_t pos)
    {
        if (pos > m_data.size())
            throw CESL::Index_Out_Of_Range("io: binary seek out of range");
        m_cursor = pos;
    }

    void read_bytes(void* out, std::size_t n)
    {
        if (n > remaining())
            throw CESL::Index_Out_Of_Range("io: binary read out of range");
        if (n) std::memcpy(out, m_data.data() + m_cursor, n);
        m_cursor += n;
    }

    std::uint8_t u8() { return read_int<std::uint8_t>(); }
    std::uint16_t u16() { return read_int<std::uint16_t>(); }
    std::uint32_t u32() { return read_int<std::uint32_t>(); }
    std::uint64_t u64() { return read_int<std::uint64_t>(); }

    std::string read_string(std::size_t n)
    {
        if (n > remaining())
            throw CESL::Index_Out_Of_Range("io: binary string out of range");
        std::string out = m_data.substr(m_cursor, n);
        m_cursor += n;
        return out;
    }

    template <class T>
    T read_int()
    {
        static_assert(std::is_unsigned_v<T> && sizeof(T) <= 8);
        unsigned char raw[sizeof(T)];
        read_bytes(raw, sizeof(T));
        T value = 0;
        if (m_le)
            for (std::size_t i = sizeof(T); i-- > 0;) value = static_cast<T>((value << 8) | raw[i]);
        else
            for (std::size_t i = 0; i < sizeof(T); ++i) value = static_cast<T>((value << 8) | raw[i]);
        return value;
    }
private:
    std::string m_data;
    std::size_t m_cursor = 0;
    bool m_le;
};

} // namespace io
} // namespace CESL

#endif // CESL_IO_BINARY_READER_H_
