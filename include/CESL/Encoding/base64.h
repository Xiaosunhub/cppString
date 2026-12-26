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

// <CESL/Encoding/base64.h> — standard and URL-safe Base64 facade reusing CESL::coding
#ifndef CESL_ENCODING_BASE64_H_
#define CESL_ENCODING_BASE64_H_

#include <CESL/String/coding.h>

namespace CESL {
namespace encoding {

using CESL::coding::toBase64;
using CESL::coding::fromBase64;
using CESL::coding::toBase64Url;
using CESL::coding::fromBase64Url;
using CESL::coding::toBase32;
using CESL::coding::fromBase32;
using CESL::coding::toBase58;
using CESL::coding::fromBase58;

inline String encode_base64(const String& data) { return toBase64(data); }
inline String decode_base64(const String& text) { return fromBase64(text); }

} // namespace encoding
} // namespace CESL

#endif // CESL_ENCODING_BASE64_H_
