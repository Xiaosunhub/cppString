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

// <CESL/Utility/command_line.h> — command-line option parser (flags, --key=value, positional args)
#ifndef CESL_UTILITY_COMMAND_LINE_H_
#define CESL_UTILITY_COMMAND_LINE_H_

#include <CESL/String/cppString.h>
#include <map>
#include <vector>

namespace CESL {
namespace utility {

struct CommandLine {
    std::map<CESL::String, CESL::String> options;
    std::vector<CESL::String> positionals;

    static CommandLine parse(int argc, char* argv[])
    {
        CommandLine cl;
        for (int i = 1; i < argc; ++i)
        {
            CESL::String arg(argv[i]);
            if (arg.size() > 2 && arg.substr(0, 2) == "--")
            {
                const std::size_t eq = arg.find('=');
                if (eq != CESL::String::npos)
                    cl.options[arg.substr(2, eq - 2)] = arg.substr(eq + 1);
                else
                    cl.options[arg.substr(2)] = "true";
            }
            else if (arg.size() > 1 && arg[0] == '-')
                cl.options[arg.substr(1)] = "true";
            else
                cl.positionals.push_back(std::move(arg));
        }
        return cl;
    }
    bool has(const CESL::String& key) const noexcept
    { return options.find(key) != options.end(); }
    CESL::String get(const CESL::String& key, const CESL::String& fallback = "") const
    {
        auto it = options.find(key);
        return it == options.end() ? fallback : it->second;
    }
};

} // namespace utility
} // namespace CESL

#endif // CESL_UTILITY_COMMAND_LINE_H_
