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

// <CESL/IO/buffer_stream.h> — in-memory byte buffer with stream-like cursor
#ifndef CESL_IO_BUFFER_STREAM_H_
#define CESL_IO_BUFFER_STREAM_H_

#include <CESL/Config.h>
#include <vector>
#include <cstdint>
#include <string>
#include <algorithm>
#include <CESL/String/cppString.h>

namespace CESL {
namespace io {

class BufferStream {
public:
    explicit BufferStream(std::size_t reserve_bytes = 0) { m_data.reserve(reserve_bytes); }
    explicit BufferStream(const std::string& bytes)
        : m_data(bytes.begin(), bytes.end()) {}

    void write(const void* data, std::size_t size)
    {
        if (!data && size != 0)
            throw CESL::Invalid_Argument("io: null buffer with non-zero size");
        const auto* p = static_cast<const unsigned char*>(data);
        m_data.insert(m_data.end(), p, p + size);
    }
    std::size_t read(void* out, std::size_t size)
    {
        if (!out && size != 0)
            throw CESL::Invalid_Argument("io: null output buffer");
        const std::size_t n = std::min(size, m_data.size() - m_cursor);
        if (n) std::memcpy(out, m_data.data() + m_cursor, n);
        m_cursor += n;
        return n;
    }
    void seek(std::size_t pos)
    {
        if (pos > m_data.size())
            throw CESL::Index_Out_Of_Range("io: seek beyond buffer");
        m_cursor = pos;
    }
    void clear() noexcept { m_data.clear(); m_cursor = 0; }
    std::size_t size() const noexcept { return m_data.size(); }
    std::size_t tell() const noexcept { return m_cursor; }
    bool eof() const noexcept { return m_cursor >= m_data.size(); }
    const std::vector<unsigned char>& data() const noexcept { return m_data; }
private:
    std::vector<unsigned char> m_data;
    std::size_t m_cursor = 0;
};

} // namespace io
} // namespace CESL

#endif // CESL_IO_BUFFER_STREAM_H_
