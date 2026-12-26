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

// <CESL/IO/memory_stream.h> — std::streambuf / std::istream adapters over a memory buffer
#ifndef CESL_IO_MEMORY_STREAM_H_
#define CESL_IO_MEMORY_STREAM_H_

#include <CESL/Config.h>
#include <streambuf>
#include <istream>
#include <ostream>
#include <string>
#include <cstring>

namespace CESL {
namespace io {

class MemoryReadBuffer : public std::streambuf {
public:
    MemoryReadBuffer(const char* data, std::size_t size)
    { setg(const_cast<char*>(data), const_cast<char*>(data), const_cast<char*>(data + size)); }
};

class MemoryInputStream : public std::istream {
public:
    MemoryInputStream(const char* data, std::size_t size)
        : std::istream(&m_buf), m_buf(data, size) {}
    explicit MemoryInputStream(const std::string& text)
        : std::istream(&m_buf), m_buf(text.data(), text.size()) {}
private:
    MemoryReadBuffer m_buf;
};

class MemoryWriteBuffer : public std::streambuf {
public:
    explicit MemoryWriteBuffer(std::size_t capacity = 1024) { m_data.reserve(capacity); }
    const std::string& str() const noexcept { return m_data; }
protected:
    int_type overflow(int_type ch) override
    {
        if (traits_type::eq_int_type(ch, traits_type::eof())) return traits_type::not_eof(ch);
        m_data.push_back(traits_type::to_char_type(ch));
        return ch;
    }
    std::streamsize xsputn(const char* s, std::streamsize n) override
    {
        m_data.append(s, static_cast<std::size_t>(n));
        return n;
    }
private:
    std::string m_data;
};

class MemoryOutputStream : public std::ostream {
public:
    explicit MemoryOutputStream(std::size_t capacity = 1024)
        : std::ostream(&m_buf), m_buf(capacity) {}
    std::string str() const { return m_buf.str(); }
private:
    MemoryWriteBuffer m_buf;
};

} // namespace io
} // namespace CESL

#endif // CESL_IO_MEMORY_STREAM_H_
