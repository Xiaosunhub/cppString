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

// <CESL/Network/http_server.h> — minimal HTTP/1.1 request parser and response formatter
#ifndef CESL_NETWORK_HTTP_SERVER_H_
#define CESL_NETWORK_HTTP_SERVER_H_

#include <CESL/String/cppString.h>
#include <map>
#include <sstream>
#include <string>
#include <cctype>

namespace CESL {
namespace network {

struct HttpRequest {
    std::string method;
    std::string target;
    std::string version = "HTTP/1.1";
    std::map<std::string, std::string> headers;
    std::string body;

    const std::string* header(const std::string& name) const
    {
        auto it = headers.find(name);
        return it == headers.end() ? nullptr : &it->second;
    }
};

struct HttpResponse {
    int status = 200;
    std::string reason = "OK";
    std::map<std::string, std::string> headers;
    std::string body;

    std::string to_string() const
    {
        std::ostringstream oss;
        oss << "HTTP/1.1 " << status << ' ' << reason << "\r\n";
        bool has_type = false;
        for (const auto& kv : headers)
        {
            oss << kv.first << ": " << kv.second << "\r\n";
            if (kv.first == "Content-Type") has_type = true;
        }
        if (!has_type) oss << "Content-Type: text/plain; charset=utf-8\r\n";
        oss << "Content-Length: " << body.size() << "\r\n";
        oss << "Connection: close\r\n\r\n" << body;
        return oss.str();
    }
};

inline HttpRequest parse_request(const std::string& raw)
{
    const std::size_t sep = raw.find("\r\n\r\n");
    if (sep == std::string::npos)
        throw CESL::Invalid_Format("network: incomplete HTTP headers");
    std::istringstream head(raw.substr(0, sep));
    HttpRequest req;
    if (!(head >> req.method >> req.target >> req.version))
        throw CESL::Invalid_Format("network: invalid HTTP request line");
    std::string line;
    while (std::getline(head >> std::ws, line))
    {
        const std::size_t colon = line.find(':');
        if (colon == std::string::npos) continue;
        std::string key = line.substr(0, colon);
        std::string value = line.substr(colon + 1);
        for (char& c : key) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        const std::size_t b = value.find_first_not_of(" \t");
        if (b != std::string::npos) value.erase(0, b);
        req.headers[key] = value;
    }
    req.body = raw.substr(sep + 4);
    return req;
}

} // namespace network
} // namespace CESL

#endif // CESL_NETWORK_HTTP_SERVER_H_
