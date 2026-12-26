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

// <CESL/Memory/unique_ptr_utils.h> — unique_ptr creation and cloning helpers
#ifndef CESL_MEMORY_UNIQUE_PTR_UTILS_H_
#define CESL_MEMORY_UNIQUE_PTR_UTILS_H_

#include <CESL/Config.h>
#include <memory>
#include <type_traits>

namespace CESL {
namespace memory {

// Allocates an uninitialized array of n elements (value-initialized).
template <class T>
std::unique_ptr<T[]> make_unique_array(std::size_t n)
{ return std::make_unique<T[]>(n); }

// Clones an object when T is copy-constructible.
template <class T>
auto clone_unique(const std::unique_ptr<T>& ptr)
{
    if constexpr (std::is_copy_constructible_v<T>)
        return ptr ? std::make_unique<T>(*ptr) : nullptr;
    else
        return std::unique_ptr<T>(nullptr);
}

template <class T, class Deleter>
bool is_valid(const std::unique_ptr<T, Deleter>& ptr) noexcept
{ return static_cast<bool>(ptr); }

} // namespace memory
} // namespace CESL

#endif // CESL_MEMORY_UNIQUE_PTR_UTILS_H_
