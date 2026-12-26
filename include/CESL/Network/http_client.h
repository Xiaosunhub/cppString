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

// <CESL/Network/http_client.h> — HTTP client facade reusing CESL::csurl with convenience helpers
#ifndef CESL_NETWORK_HTTP_CLIENT_H_
#define CESL_NETWORK_HTTP_CLIENT_H_

#include <CESL/IO/csurl.h>
#include <CESL/Network/url.h>
#include <CESL/String/cppString.h>

namespace CESL {
namespace network {

using CESL::csurl::Options;
using CESL::csurl::Response;
using CESL::csurl::fetch;

inline Response get(const String& url, int timeout_ms = 5000)
{
    Options opts;
    opts.timeout_ms = timeout_ms;
    return CESL::csurl::get(url, opts);
}

inline String get_text(const String& url, int timeout_ms = 5000)
{
    Response r = get(url, timeout_ms);
    if (r.status < 200 || r.status >= 300)
        throw CESL::Invalid_Operation("network: HTTP status error");
    return r.body;
}

} // namespace network
} // namespace CESL

#endif // CESL_NETWORK_HTTP_CLIENT_H_
