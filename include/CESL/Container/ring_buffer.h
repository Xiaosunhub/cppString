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

// <CESL/Container/ring_buffer.h> — fixed-capacity circular buffer (reuses containers.h)
#ifndef CESL_CONTAINER_RING_BUFFER_H_
#define CESL_CONTAINER_RING_BUFFER_H_

#include <CESL/Container/containers.h>

namespace CESL {
namespace containers {

using CESL::containers::ring_buffer;

// Pushes all items from a range; oldest entries are overwritten when full.
template <class T, class Range>
void push_range(ring_buffer<T>& buffer, const Range& range)
{
    for (auto&& v : range) buffer.push_back(v);
}

} // namespace containers
} // namespace CESL

#endif // CESL_CONTAINER_RING_BUFFER_H_
