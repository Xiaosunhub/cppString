// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files(the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and /or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions :
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#ifndef CESL_LANGCVT_CPPCVT_H_
#define CESL_LANGCVT_CPPCVT_H_

#include <CESL/String/langcvt/langcvt.h>

namespace CESL::cppcvt
{
	struct CESL_EXPORT Options : langcvt::CommonOptions
	{
		String compiler{};               // empty = auto-detect c++ / g++ / clang++ / cl
		std::vector<String> arguments{}; // extra compile arguments
	};

	// First available C++ compiler driver name. Never executes anything.
	[[nodiscard]] String default_compiler();

	// Write `source` to a unique temporary .cpp file, compile it and run the
	// produced executable. A failing compilation is reported through the
	// returned Result (ok() is false, diagnostics in out / err); the binary
	// is never started. The temporary directory is removed before returning.
	[[nodiscard]] langcvt::Result run(const String& source,
		const Options& options = {});

	// run() returning stdout only. Throws Invalid_Operation on failure.
	[[nodiscard]] String eval(const String& source,
		const Options& options = {});
}

#endif // CESL_LANGCVT_CPPCVT_H_
