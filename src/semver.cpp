// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_

#include "semver.h"
#include <limits>

namespace
{
	bool is_ident_char(char c) noexcept
	{
		const unsigned char uc = static_cast<unsigned char>(c);
		return std::isalnum(uc) || c == '-';
	}

	bool is_numeric(const StdString& s) noexcept
	{
		return !s.empty() && std::all_of(s.begin(), s.end(), [](char c) {
			return std::isdigit(static_cast<unsigned char>(c)) != 0;
		});
	}

	// "0" or a number without leading zeros.
	bool is_valid_number(const StdString& s) noexcept
	{
		return is_numeric(s) && (s.size() == 1 || s[0] != '0');
	}

	// Dot-separated identifiers, each [0-9A-Za-z-]+. require no leading zeros
	// on purely numeric identifiers (prerelease) unless allow_leading_zero (build).
	bool valid_idents(const StdString& s, bool allow_leading_zero) noexcept
	{
		if (s.empty())
			return false;

		std::size_t start = 0;

		while (true)
		{
			const std::size_t dot = s.find('.', start);
			const StdString ident = s.substr(start,
				dot == StdString::npos ? StdString::npos : dot - start);

			if (ident.empty())
				return false;

			if (!std::all_of(ident.begin(), ident.end(), is_ident_char))
				return false;

			if (!allow_leading_zero && is_numeric(ident)
				&& ident.size() > 1 && ident[0] == '0')
			{
				return false;
			}

			if (dot == StdString::npos)
				break;

			start = dot + 1;
		}

		return true;
	}

	struct Version
	{
		long long major = 0;
		long long minor = 0;
		long long patch = 0;
		std::vector<StdString> prerelease; // empty when there is none
	};

	// Split off "+build", validate core + prerelease, parse into Version.
	// Returns false when the string is not valid semver.
	bool parse(const StdString& src, Version& out) noexcept
	{
		StdString s = src;

		const std::size_t plus = s.find('+');

		if (plus != StdString::npos)
		{
			if (s.find('+', plus + 1) != StdString::npos)
				return false;

			if (!valid_idents(s.substr(plus + 1), true))
				return false;

			s = s.substr(0, plus);
		}

		const std::size_t dash = s.find('-');

		if (dash != StdString::npos)
		{
			if (!valid_idents(s.substr(dash + 1), false))
				return false;

			StdString pre = s.substr(dash + 1);
			s = s.substr(0, dash);

			// Split prerelease into identifiers.
			std::size_t start = 0;

			while (true)
			{
				const std::size_t dot = pre.find('.', start);
				out.prerelease.push_back(pre.substr(start,
					dot == StdString::npos ? StdString::npos : dot - start));

				if (dot == StdString::npos)
					break;

				start = dot + 1;
			}
		}

		// Core: exactly three dot-separated numbers.
		const std::size_t d1 = s.find('.');

		if (d1 == StdString::npos)
			return false;

		const std::size_t d2 = s.find('.', d1 + 1);

		if (d2 == StdString::npos || s.find('.', d2 + 1) != StdString::npos)
			return false;

		const StdString major = s.substr(0, d1);
		const StdString minor = s.substr(d1 + 1, d2 - d1 - 1);
		const StdString patch = s.substr(d2 + 1);

		if (!is_valid_number(major) || !is_valid_number(minor) || !is_valid_number(patch))
			return false;

		try
		{
			out.major = std::stoll(major);
			out.minor = std::stoll(minor);
			out.patch = std::stoll(patch);
		}
		catch (...)
		{
			return false;
		}

		return true;
	}

	int compare_idents(const StdString& a, const StdString& b) noexcept
	{
		const bool a_num = is_numeric(a);
		const bool b_num = is_numeric(b);

		if (a_num && b_num)
		{
			if (a.size() != b.size())
				return a.size() < b.size() ? -1 : 1;

			return a.compare(b);
		}

		if (a_num) return -1; // numeric identifiers rank below alphanumeric ones
		if (b_num) return 1;

		return a.compare(b);
	}
}

bool CESL::semver::is_valid(const String& s) noexcept
{
	Version version{};
	return parse(s.s_str(), version);
}

int CESL::semver::compare(const String& a, const String& b)
{
	Version lhs{}, rhs{};

	if (!parse(a.s_str(), lhs))
		throw CESL::Invalid_Format("Left operand is not valid semver: " + a.s_str());

	if (!parse(b.s_str(), rhs))
		throw CESL::Invalid_Format("Right operand is not valid semver: " + b.s_str());

	if (lhs.major != rhs.major) return lhs.major < rhs.major ? -1 : 1;
	if (lhs.minor != rhs.minor) return lhs.minor < rhs.minor ? -1 : 1;
	if (lhs.patch != rhs.patch) return lhs.patch < rhs.patch ? -1 : 1;

	// A version with a prerelease ranks below the same version without one.
	if (lhs.prerelease.empty() != rhs.prerelease.empty())
		return lhs.prerelease.empty() ? 1 : -1;

	const std::size_t common = (std::min)(lhs.prerelease.size(), rhs.prerelease.size());

	for (std::size_t i = 0; i < common; ++i)
	{
		const int result = compare_idents(lhs.prerelease[i], rhs.prerelease[i]);

		if (result != 0)
			return result < 0 ? -1 : 1;
	}

	if (lhs.prerelease.size() != rhs.prerelease.size())
		return lhs.prerelease.size() < rhs.prerelease.size() ? -1 : 1;

	return 0;
}

namespace
{
	CESL::String bump(const CESL::String& s, int component)
	{
		Version v{};

		if (!parse(s.s_str(), v))
			throw CESL::Invalid_Format("Not valid semver in bump: " + s.s_str());

		// Parsed components are capped at LLONG_MAX by std::stoll; bumping
		// that value would be a signed overflow (undefined behaviour).
		constexpr long long limit = (std::numeric_limits<long long>::max)();
		if ((component == 0 && v.major == limit)
			|| (component == 1 && v.minor == limit)
			|| (component == 2 && v.patch == limit))
		{
			throw CESL::Invalid_Operation("Version component overflow in semver bump.");
		}

		switch (component)
		{
		case 0: ++v.major; v.minor = 0; v.patch = 0; break;
		case 1: ++v.minor; v.patch = 0; break;
		default: ++v.patch; break;
		}

		return CESL::String(std::to_string(v.major) + "."
			+ std::to_string(v.minor) + "." + std::to_string(v.patch));
	}
}

CESL::String CESL::semver::bump_major(const String& s)
{
	return bump(s, 0);
}

CESL::String CESL::semver::bump_minor(const String& s)
{
	return bump(s, 1);
}

CESL::String CESL::semver::bump_patch(const String& s)
{
	return bump(s, 2);
}
