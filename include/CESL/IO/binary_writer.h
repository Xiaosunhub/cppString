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

// <CESL/IO/binary_writer.h> — little/big-endian binary writer with append semantics
#ifndef CESL_IO_BINARY_WRITER_H_
#define CESL_IO_BINARY_WRITER_H_

#include <CESL/Config.h>
#include <string>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include <CESL/String/cppString.h>

namespace CESL {
namespace io {

class BinaryWriter {
public:
    explicit BinaryWriter(bool little_endian = true) : m_le(little_endian) {}
    explicit BinaryWriter(std::string initial, bool little_endian = true)
        : m_data(std::move(initial)), m_le(little_endian) {}

    void write_bytes(const void* data, std::size_t n)
    {
        if (!data && n != 0)
            throw CESL::Invalid_Argument("io: null source buffer");
        const auto* p = static_cast<const unsigned char*>(data);
        m_data.append(reinterpret_cast<const char*>(p), n);
    }
    void u8(std::uint8_t v) { write_int(v); }
    void u16(std::uint16_t v) { write_int(v); }
    void u32(std::uint32_t v) { write_int(v); }
    void u64(std::uint64_t v) { write_int(v); }
    void write_string(const std::string& text) { m_data += text; }

    template <class T>
    void write_int(T value)
    {
        static_assert(std::is_unsigned_v<T> && sizeof(T) <= 8);
        unsigned char raw[sizeof(T)];
        if (m_le)
            for (std::size_t i = 0; i < sizeof(T); ++i)
                raw[i] = static_cast<unsigned char>((value >> (8 * i)) & 0xFFu);
        else
            for (std::size_t i = sizeof(T); i-- > 0;)
                raw[sizeof(T) - 1 - i] = static_cast<unsigned char>((value >> (8 * i)) & 0xFFu);
        write_bytes(raw, sizeof(T));
    }

    const std::string& data() const noexcept { return m_data; }
    std::size_t size() const noexcept { return m_data.size(); }
    void clear() noexcept { m_data.clear(); }
private:
    std::string m_data;
    bool m_le;
};

} // namespace io
} // namespace CESL

#endif // CESL_IO_BINARY_WRITER_H_
