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

// <CESL/Network/socket.h> — cross-platform RAII socket handle with common operations
#ifndef CESL_NETWORK_SOCKET_H_
#define CESL_NETWORK_SOCKET_H_

#include <CESL/Config.h>
#include <cstdint>
#include <string>
#include <stdexcept>
#include <cstring>
#include <CESL/String/cppString.h>

#ifdef _WIN32
#   include <winsock2.h>
#   include <ws2tcpip.h>
#   pragma comment(lib, "ws2_32.lib")
#else
#   include <sys/socket.h>
#   include <netinet/in.h>
#   include <arpa/inet.h>
#   include <netdb.h>
#   include <fcntl.h>
#   include <unistd.h>
#endif

// Legacy 16-bit segmented-memory keywords leaked by Windows headers.
#ifdef far
#   undef far
#endif
#ifdef near
#   undef near
#endif
#ifdef pascal
#   undef pascal
#endif

namespace CESL {
namespace network {

#ifdef _WIN32
using socket_handle = SOCKET;
inline constexpr socket_handle invalid_socket = INVALID_SOCKET;
inline bool socket_valid(socket_handle h) noexcept { return h != INVALID_SOCKET; }
inline void socket_close(socket_handle h) noexcept { closesocket(h); }
#else
using socket_handle = int;
inline constexpr socket_handle invalid_socket = -1;
inline bool socket_valid(socket_handle h) noexcept { return h >= 0; }
inline void socket_close(socket_handle h) noexcept { ::close(h); }
#endif

class SocketInit {
public:
    SocketInit()
    {
#ifdef _WIN32
        WSADATA data;
        if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
            throw CESL::Invalid_Operation("network: WSAStartup failed");
#endif
    }
    ~SocketInit()
    {
#ifdef _WIN32
        WSACleanup();
#endif
    }
    SocketInit(const SocketInit&) = delete;
    SocketInit& operator=(const SocketInit&) = delete;
};

class Socket {
public:
    Socket() = default;
    explicit Socket(socket_handle h) noexcept : m_handle(h) {}
    ~Socket() { close(); }
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;
    Socket(Socket&& other) noexcept : m_handle(other.m_handle) { other.m_handle = invalid_socket; }
    Socket& operator=(Socket&& other) noexcept
    {
        if (this != &other) { close(); m_handle = other.m_handle; other.m_handle = invalid_socket; }
        return *this;
    }
    bool valid() const noexcept { return socket_valid(m_handle); }
    socket_handle handle() const noexcept { return m_handle; }
    void close() noexcept { if (valid()) { socket_close(m_handle); m_handle = invalid_socket; } }
    void set_nonblocking(bool enabled)
    {
        if (!valid()) throw CESL::Invalid_Operation("network: invalid socket");
#ifdef _WIN32
        u_long mode = enabled ? 1UL : 0UL;
        if (ioctlsocket(m_handle, FIONBIO, &mode) != 0)
#else
        int flags = fcntl(m_handle, F_GETFL, 0);
        if (flags < 0 || fcntl(m_handle, F_SETFL,
            enabled ? (flags | O_NONBLOCK) : (flags & ~O_NONBLOCK)) != 0)
#endif
            throw CESL::Invalid_Operation("network: cannot set non-blocking mode");
    }
private:
    socket_handle m_handle = invalid_socket;
};

} // namespace network
} // namespace CESL

#endif // CESL_NETWORK_SOCKET_H_
