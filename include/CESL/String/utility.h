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

#ifndef CESL_UTILITY_H_
#define CESL_UTILITY_H_

#include "cppString.h"

#include <cstdint>
#include <functional>
#include <random>
#include <vector>

namespace CESL::utility {

// =====================================================================
//  utility — random helpers, a tiny formatter and a leveled logger.
//
//  All helpers build on the standard library and CESL::String, with no
//  third-party dependencies. The logger writes to a user-supplied sink
//  so tests stay offline and deterministic.
// =====================================================================

// ---- random ----------------------------------------------------------
class CESL_EXPORT Random
{
public:
    explicit Random(std::uint64_t seed = 0);

    std::uint64_t next();
    std::uint64_t between(std::uint64_t low, std::uint64_t high);
    double real(double low = 0.0, double high = 1.0);
    bool chance(double probability);
    template <class T>
    const T& pick(const std::vector<T>& items)
    {
        if (items.empty()) throw CESL::Invalid_Argument("utility: pick from empty range");
        return items[static_cast<std::size_t>(between(0, items.size() - 1))];
    }
    void shuffle(std::vector<std::uint64_t>& items);

private:
    std::mt19937_64 m_engine;
};

// Deterministic hash of a string (FNV-1a 64) — stable across runs.
std::uint64_t hash64(const CESL::String& text);

// ---- format ----------------------------------------------------------
// Replaces "{}" placeholders in order with the string forms of args.
CESL::String format(const CESL::String& pattern,
    const std::vector<CESL::String>& args);

// Splits text on a delimiter, keeping empty fields (like str::split).
std::vector<CESL::String> split(const CESL::String& text, char delimiter);

// Joins fields with a separator.
CESL::String join(const std::vector<CESL::String>& fields,
    const CESL::String& separator);

// ---- logger ----------------------------------------------------------
enum class Level { Trace = 0, Debug = 1, Info = 2, Warn = 3, Error = 4 };

class CESL_EXPORT Logger
{
public:
    using Sink = std::function<void(Level, const CESL::String&)>;

    explicit Logger(Sink sink = {}, Level threshold = Level::Info);

    void log(Level level, const CESL::String& message);
    void trace(const CESL::String& message) { log(Level::Trace, message); }
    void debug(const CESL::String& message) { log(Level::Debug, message); }
    void info(const CESL::String& message) { log(Level::Info, message); }
    void warn(const CESL::String& message) { log(Level::Warn, message); }
    void error(const CESL::String& message) { log(Level::Error, message); }

    void set_threshold(Level level) noexcept { m_threshold = level; }
    [[nodiscard]] Level threshold() const noexcept { return m_threshold; }
    [[nodiscard]] std::size_t emitted() const noexcept { return m_emitted; }
    [[nodiscard]] static const char* level_name(Level level) noexcept;

private:
    Sink m_sink{};
    Level m_threshold = Level::Info;
    std::size_t m_emitted = 0;
};

} // namespace CESL::utility

#endif // CESL_UTILITY_H_
