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

// <CESL/Network/address.h> — hostname/IPv4/IPv6 address with port and resolution
#ifndef CESL_NETWORK_ADDRESS_H_
#define CESL_NETWORK_ADDRESS_H_

#include <CESL/Network/socket.h>
#include <string>
#include <cstdint>
#include <vector>
#include <CESL/String/cppString.h>

namespace CESL {
namespace network {

struct Address {
    std::string host;
    std::uint16_t port = 0;

    Address() = default;
    Address(std::string h, std::uint16_t p) : host(std::move(h)), port(p)
    {
        if (p == 0) throw CESL::Invalid_Argument("network: port must be non-zero");
    }
    std::string to_string() const { return host + ":" + std::to_string(port); }
    bool operator==(const Address&) const noexcept = default;
};

// Resolves a host/service into a list of sockaddr_storage addresses.
inline std::vector<sockaddr_storage> resolve(const std::string& host,
    std::uint16_t port, bool passive = false)
{
    SocketInit init;
    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = passive ? AI_PASSIVE : 0;
    addrinfo* result = nullptr;
    const std::string service = std::to_string(port);
    if (getaddrinfo(host.empty() ? nullptr : host.c_str(), service.c_str(),
                    &hints, &result) != 0)
        throw CESL::Invalid_Argument("network: host resolution failed");
    std::vector<sockaddr_storage> out;
    for (addrinfo* p = result; p != nullptr; p = p->ai_next)
    {
        sockaddr_storage storage{};
        std::memcpy(&storage, p->ai_addr, p->ai_addrlen);
        out.push_back(storage);
    }
    freeaddrinfo(result);
    return out;
}

} // namespace network
} // namespace CESL

#endif // CESL_NETWORK_ADDRESS_H_
