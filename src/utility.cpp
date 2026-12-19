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

#include "utility.h"

#include <algorithm>
#include <chrono>

namespace CESL::utility {

Random::Random(std::uint64_t seed)
    : m_engine(seed == 0
        ? static_cast<std::uint64_t>(
            std::chrono::steady_clock::now().time_since_epoch().count())
        : seed)
{
}

std::uint64_t Random::next()
{
    return m_engine();
}

std::uint64_t Random::between(std::uint64_t low, std::uint64_t high)
{
    if (low > high)
        throw CESL::Invalid_Argument("utility: random range is inverted");
    if (low == high) return low;
    std::uniform_int_distribution<std::uint64_t> distribution(low, high);
    return distribution(m_engine);
}

double Random::real(double low, double high)
{
    if (low > high)
        throw CESL::Invalid_Argument("utility: real range is inverted");
    std::uniform_real_distribution<double> distribution(low, high);
    return distribution(m_engine);
}

bool Random::chance(double probability)
{
    if (probability <= 0.0) return false;
    if (probability >= 1.0) return true;
    return real(0.0, 1.0) < probability;
}

void Random::shuffle(std::vector<std::uint64_t>& items)
{
    std::shuffle(items.begin(), items.end(), m_engine);
}

CESL::String Random::string(std::size_t n, const CESL::String& alphabet)
{
    if (alphabet.empty())
        throw CESL::Invalid_Argument("utility: random alphabet is empty");
    CESL::String result;
    result.reserve(n);
    for (std::size_t i = 0; i < n; ++i)
        result += alphabet[static_cast<std::size_t>(between(0, alphabet.size() - 1))];
    return result;
}

Stopwatch::Stopwatch() noexcept
    : m_start(std::chrono::steady_clock::now())
{
}

void Stopwatch::reset() noexcept
{
    m_start = std::chrono::steady_clock::now();
}

double Stopwatch::elapsed_ms() const noexcept
{
    const auto now = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(now - m_start).count();
}

double Stopwatch::elapsed_s() const noexcept
{
    const auto now = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(now - m_start).count();
}

std::uint64_t hash64(const CESL::String& text)
{
    std::uint64_t hash = 14695981039346656037ULL;
    for (const char ch : text)
    {
        hash ^= static_cast<unsigned char>(ch);
        hash *= 1099511628211ULL;
    }
    return hash;
}

CESL::String format(const CESL::String& pattern,
    const std::vector<CESL::String>& args)
{
    CESL::String out;
    std::size_t arg = 0;
    for (std::size_t i = 0; i < pattern.size(); ++i)
    {
        if (pattern[i] == '{' && i + 1 < pattern.size() && pattern[i + 1] == '}')
        {
            if (arg < args.size())
                out += args[arg++];
            else
                out += "{}";
            ++i;
        }
        else
            out.push_back(pattern[i]);
    }
    return out;
}

std::vector<CESL::String> split(const CESL::String& text, char delimiter)
{
    std::vector<CESL::String> fields;
    std::size_t begin = 0;
    for (std::size_t i = 0; i <= text.size(); ++i)
    {
        if (i == text.size() || text[i] == delimiter)
        {
            fields.push_back(text.substr(begin, i - begin));
            begin = i + 1;
        }
    }
    return fields;
}

CESL::String join(const std::vector<CESL::String>& fields,
    const CESL::String& separator)
{
    CESL::String out;
    for (std::size_t i = 0; i < fields.size(); ++i)
    {
        if (i > 0) out += separator;
        out += fields[i];
    }
    return out;
}

Logger::Logger(Sink sink, Level threshold)
    : m_sink(std::move(sink)), m_threshold(threshold)
{
}

void Logger::log(Level level, const CESL::String& message)
{
    if (static_cast<int>(level) < static_cast<int>(m_threshold))
        return;
    ++m_emitted;
    if (m_sink)
        m_sink(level, CESL::String(level_name(level)) + ": " + message);
}

const char* Logger::level_name(Level level) noexcept
{
    switch (level)
    {
    case Level::Trace: return "TRACE";
    case Level::Debug: return "DEBUG";
    case Level::Info:  return "INFO";
    case Level::Warn:  return "WARN";
    case Level::Error: return "ERROR";
    }
    return "UNKNOWN";
}

} // namespace CESL::utility
