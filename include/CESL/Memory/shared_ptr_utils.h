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

// <CESL/Memory/shared_ptr_utils.h> — shared_ptr / weak_ptr convenience helpers
#ifndef CESL_MEMORY_SHARED_PTR_UTILS_H_
#define CESL_MEMORY_SHARED_PTR_UTILS_H_

#include <CESL/Config.h>
#include <memory>

namespace CESL {
namespace memory {

template <class T>
bool expired(const std::weak_ptr<T>& wp) noexcept { return wp.expired(); }

// Locks a weak_ptr or returns the provided fallback.
template <class T>
std::shared_ptr<T> lock_or(const std::weak_ptr<T>& wp, std::shared_ptr<T> fallback)
{
    auto p = wp.lock();
    return p ? p : std::move(fallback);
}

template <class T>
std::shared_ptr<T> make_shared_array(std::size_t n)
{ return std::allocate_shared<T[]>(std::allocator<T[]>{}, n); }

template <class T>
long use_count(const std::shared_ptr<T>& p) noexcept { return p.use_count(); }

} // namespace memory
} // namespace CESL

#endif // CESL_MEMORY_SHARED_PTR_UTILS_H_
