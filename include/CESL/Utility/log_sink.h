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

// <CESL/Utility/log_sink.h> — reusable log sinks (callback / file / ostream)
#ifndef CESL_UTILITY_LOG_SINK_H_
#define CESL_UTILITY_LOG_SINK_H_

#include <CESL/Meta/utility.h>
#include <fstream>
#include <iostream>
#include <CESL/String/cppString.h>

namespace CESL {
namespace utility {

class OStreamSink {
public:
    explicit OStreamSink(std::ostream& out) : m_out(&out) {}
    void operator()(Level level, const CESL::String& message)
    { (*m_out) << '[' << Logger::level_name(level) << "] " << message.s_str() << '\n'; }
private:
    std::ostream* m_out;
};

class FileSink {
public:
    explicit FileSink(const std::string& path, bool append = true)
        : m_out(path, append ? std::ios::app : std::ios::trunc)
    {
        if (!m_out) throw CESL::Invalid_Operation("utility: cannot open log file");
    }
    void operator()(Level level, const CESL::String& message)
    {
        m_out << '[' << Logger::level_name(level) << "] " << message.s_str() << '\n';
        m_out.flush();
    }
private:
    std::ofstream m_out;
};

inline std::function<void(Level, const CESL::String&)> stderr_sink()
{ return OStreamSink(std::cerr); }

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_LOG_SINK_H_
