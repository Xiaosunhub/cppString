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

// <CESL/Network/tcp_socket.h> — TCP connect/listen/accept and exact send/recv helpers
#ifndef CESL_NETWORK_TCP_SOCKET_H_
#define CESL_NETWORK_TCP_SOCKET_H_

#include <CESL/Network/address.h>
#include <vector>
#include <CESL/String/cppString.h>

namespace CESL {
namespace network {

class TcpSocket : public Socket {
public:
    TcpSocket() : Socket(::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)) {}

    void connect_to(const Address& addr)
    {
        auto list = resolve(addr.host, addr.port);
        if (list.empty()) throw CESL::Invalid_Argument("network: no address resolved");
        for (const auto& sa : list)
        {
            if (::connect(handle(), reinterpret_cast<const sockaddr*>(&sa),
                          sizeof(sa)) == 0) return;
        }
        throw CESL::Invalid_Operation("network: TCP connect failed");
    }

    void bind_to(const Address& addr)
    {
        auto list = resolve(addr.host, addr.port, true);
        if (list.empty()) throw CESL::Invalid_Argument("network: no bind address");
        int opt = 1;
        setsockopt(handle(), SOL_SOCKET, SO_REUSEADDR,
            reinterpret_cast<const char*>(&opt), sizeof(opt));
        if (::bind(handle(), reinterpret_cast<const sockaddr*>(&list[0]),
                   sizeof(list[0])) != 0)
            throw CESL::Invalid_Operation("network: TCP bind failed");
    }

    void listen(int backlog = 16)
    {
        if (::listen(handle(), backlog) != 0)
            throw CESL::Invalid_Operation("network: TCP listen failed");
    }

    TcpSocket accept_connection()
    {
        socket_handle h = ::accept(handle(), nullptr, nullptr);
        if (!socket_valid(h)) throw CESL::Invalid_Operation("network: TCP accept failed");
        return TcpSocket(h);
    }

    std::size_t send_all(const void* data, std::size_t size)
    {
        const char* p = static_cast<const char*>(data);
        std::size_t sent = 0;
        while (sent < size)
        {
            int n = ::send(handle(), p + sent,
                static_cast<int>(std::min<std::size_t>(size - sent, 0x7FFFFFFFu)), 0);
            if (n <= 0) break;
            sent += static_cast<std::size_t>(n);
        }
        return sent;
    }

    std::string recv_all(std::size_t max_bytes = 65536)
    {
        std::string out;
        char buf[4096];
        while (out.size() < max_bytes)
        {
            int n = ::recv(handle(), buf,
                static_cast<int>(std::min<std::size_t>(sizeof(buf), max_bytes - out.size())), 0);
            if (n <= 0) break;
            out.append(buf, static_cast<std::size_t>(n));
        }
        return out;
    }

private:
    explicit TcpSocket(socket_handle h) : Socket(h) {}
};

} // namespace network
} // namespace CESL

#endif // CESL_NETWORK_TCP_SOCKET_H_
