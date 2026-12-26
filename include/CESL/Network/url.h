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

// <CESL/Network/url.h> — URL parsing facade reusing CESL::url::Url
#ifndef CESL_NETWORK_URL_H_
#define CESL_NETWORK_URL_H_

#include <CESL/IO/url.h>

namespace CESL {
namespace network {

using CESL::url::Url;

inline Url parse_url(const String& text) { return Url(text); }

inline bool is_http_url(const String& text)
{
    try
    {
        Url u(text);
        return u.scheme() == "http" || u.scheme() == "https";
    }
    catch (...) { return false; }
}

} // namespace network
} // namespace CESL

#endif // CESL_NETWORK_URL_H_
