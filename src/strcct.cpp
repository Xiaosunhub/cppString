// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_

#include "strcct.h"

namespace cppstr::strcct
{
	namespace detail
	{
		// Shared slow path for concat(): one append per part.
		void append_bytes(cppString& out, std::string_view bytes) noexcept
		{
			if (!bytes.empty())
				out.append(bytes.data(), bytes.size());
		}

		// Shared slow path for join(): insert sep before every part
		// except the first.
		void append_separator(cppString& out, std::string_view sep, bool& first) noexcept
		{
			if (first)
			{
				first = false;
				return;
			}

			if (!sep.empty())
				out.append(sep.data(), sep.size());
		}
	}
}
