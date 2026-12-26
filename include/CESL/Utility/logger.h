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

// <CESL/Utility/logger.h> — leveled logger facade reusing Meta/utility.h
#ifndef CESL_UTILITY_LOGGER_H_
#define CESL_UTILITY_LOGGER_H_

#include <CESL/Meta/utility.h>

namespace CESL {
namespace utility {

using CESL::utility::Level;
using CESL::utility::Logger;

// Builds a logger writing to a callback sink.
inline Logger make_logger(Level threshold, std::function<void(Level, const CESL::String&)> sink)
{
    Logger logger;
    logger.set_threshold(threshold);
    logger.set_sink(std::move(sink));
    return logger;
}

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_LOGGER_H_
