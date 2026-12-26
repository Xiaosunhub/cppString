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

// <CESL/Network/network_utils.h> — network helpers: port validation, byte order, IP checks
#ifndef CESL_NETWORK_NETWORK_UTILS_H_
#define CESL_NETWORK_NETWORK_UTILS_H_

#include <CESL/Network/socket.h>
#include <CESL/String/validate.h>
#include <cstdint>
#include <algorithm>

namespace CESL {
namespace network {

inline bool valid_port(unsigned port) noexcept { return port >= 1 && port <= 65535; }

inline std::uint16_t host_to_network16(std::uint16_t v) noexcept { return htons(v); }
inline std::uint32_t host_to_network32(std::uint32_t v) noexcept { return htonl(v); }
inline std::uint16_t network_to_host16(std::uint16_t v) noexcept { return ntohs(v); }
inline std::uint32_t network_to_host32(std::uint32_t v) noexcept { return ntohl(v); }

inline bool is_ipv4_text(const CESL::String& text) noexcept
{ return CESL::validate::is_ipv4(text); }

inline bool is_ipv6_text(const CESL::String& text) noexcept
{ return CESL::validate::is_ipv6(text); }

inline CESL::String endpoint_string(const std::string& host, std::uint16_t port)
{ return CESL::String(host) + ":" + CESL::String(std::to_string(port)); }

} // namespace network
} // namespace CESL

#endif // CESL_NETWORK_NETWORK_UTILS_H_
