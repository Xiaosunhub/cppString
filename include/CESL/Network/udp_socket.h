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

// <CESL/Network/udp_socket.h> — UDP datagram send_to / recv_from helper
#ifndef CESL_NETWORK_UDP_SOCKET_H_
#define CESL_NETWORK_UDP_SOCKET_H_

#include <CESL/Network/address.h>
#include <CESL/String/cppString.h>

namespace CESL {
namespace network {

class UdpSocket : public Socket {
public:
    UdpSocket() : Socket(::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)) {}

    void bind_to(const Address& addr)
    {
        auto list = resolve(addr.host, addr.port, true);
        if (list.empty()) throw CESL::Invalid_Argument("network: no bind address");
        if (::bind(handle(), reinterpret_cast<const sockaddr*>(&list[0]),
                   sizeof(list[0])) != 0)
            throw CESL::Invalid_Operation("network: UDP bind failed");
    }

    void send_to(const Address& addr, const void* data, std::size_t size)
    {
        auto list = resolve(addr.host, addr.port);
        if (list.empty()) throw CESL::Invalid_Argument("network: no address");
        int n = ::sendto(handle(), static_cast<const char*>(data),
            static_cast<int>(size), 0,
            reinterpret_cast<const sockaddr*>(&list[0]), sizeof(list[0]));
        if (n < 0) throw CESL::Invalid_Operation("network: UDP send failed");
    }

    std::string recv_from(std::size_t max_bytes = 65536)
    {
        std::string out(max_bytes, '\0');
        sockaddr_storage from{};
        socklen_t len = sizeof(from);
        int n = ::recvfrom(handle(), &out[0], static_cast<int>(max_bytes), 0,
            reinterpret_cast<sockaddr*>(&from), &len);
        if (n < 0) throw CESL::Invalid_Operation("network: UDP recv failed");
        out.resize(static_cast<std::size_t>(n));
        return out;
    }
};

} // namespace network
} // namespace CESL

#endif // CESL_NETWORK_UDP_SOCKET_H_
