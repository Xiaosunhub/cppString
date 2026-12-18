// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_

#include "path.h"

namespace
{
	bool is_sep(char c) noexcept
	{
		return c == '/' || c == '\\';
	}

	bool is_drive_prefix(const StdString& s) noexcept
	{
		return s.size() >= 2
			&& std::isalpha(static_cast<unsigned char>(s[0]))
			&& s[1] == ':';
	}

	StdString slashify(const StdString& src)
	{
		StdString s = src;

		for (auto& c : s)
		{
			if (c == '\\')
				c = '/';
		}

		return s;
	}
}

bool CESL::path::is_absolute(const String& p) noexcept
{
	const StdString& s = p.s_str();

	if (s.empty())
		return false;

	if (is_sep(s[0]))
		return true;

	return is_drive_prefix(s);
}

CESL::String CESL::path::join(const String& base, const String& child)
{
	if (child.empty())
		return normalize(base);

	if (base.empty() || is_absolute(child))
		return normalize(child);

	String result{ base };

	if (!result.endsWith('/') && !result.endsWith('\\'))
		result += '/';

	result += child;

	return normalize(result);
}

CESL::String CESL::path::normalize(const String& p)
{
	StdString s = slashify(p.s_str());

	if (s.empty())
		return String{ "." };

	StdString prefix;      // "C:" for drives, "" otherwise
	bool absolute = false;
	bool unc = false;

	std::size_t pos = 0;

	if (s.size() >= 2 && is_sep(s[0]) && is_sep(s[1]))
	{
		unc = true;
		absolute = true;
		pos = 2;
	}
	else if (is_drive_prefix(s))
	{
		prefix = s.substr(0, 2);
		pos = 2;

		if (pos < s.size() && is_sep(s[pos]))
			absolute = true;
	}
	else if (is_sep(s[0]))
	{
		absolute = true;
		pos = 1;
	}

	std::vector<StdString> parts;

	while (pos <= s.size())
	{
		const std::size_t end = s.find('/', pos);

		StdString part = s.substr(pos, end == StdString::npos ? StdString::npos : end - pos);

		if (!part.empty() && part != ".")
		{
			if (part == "..")
			{
				if (!parts.empty() && parts.back() != "..")
					parts.pop_back();
				else if (!absolute)
					parts.push_back("..");
			}
			else
			{
				parts.push_back(std::move(part));
			}
		}

		if (end == StdString::npos)
			break;

		pos = end + 1;
	}

	StdString body;

	for (std::size_t i = 0; i < parts.size(); ++i)
	{
		if (i > 0)
			body += '/';

		body += parts[i];
	}

	if (unc)
		return String{ "//" + body };

	if (absolute)
		return String{ prefix + "/" + body };

	if (body.empty())
	{
		// A bare drive prefix ("C:") is a valid drive-relative path;
		// only a truly empty path normalizes to ".".
		return String{ prefix.empty() ? "." : prefix };
	}

	return String{ prefix + body };
}

CESL::String CESL::path::filename(const String& p)
{
	StdString s = slashify(p.s_str());

	while (!s.empty() && s.back() == '/')
		s.pop_back();

	const std::size_t sep = s.find_last_of('/');

	return String{ sep == StdString::npos ? s : s.substr(sep + 1) };
}

CESL::String CESL::path::extension(const String& p)
{
	const StdString name = filename(p).s_str();
	const std::size_t dot = name.find_last_of('.');

	if (dot == StdString::npos || dot == 0)
		return String{};

	return String{ name.substr(dot) };
}

CESL::String CESL::path::stem(const String& p)
{
	const StdString name = filename(p).s_str();
	const std::size_t dot = name.find_last_of('.');

	if (dot == StdString::npos || dot == 0)
		return String{ name };

	return String{ name.substr(0, dot) };
}

CESL::String CESL::path::parent(const String& p)
{
	String normalized{ normalize(p) };
	const StdString& s = normalized.s_str();

	// Already at a root: ".", "/", "//", "C:" or "C:/".
	if (s == "." || s == "/" || s == "//"
		|| (is_drive_prefix(s) && (s.size() == 2 || (s.size() == 3 && s[2] == '/'))))
	{
		return normalized;
	}

	StdString body = s;
	bool absolute = false;
	StdString prefix;

	if (is_drive_prefix(body))
	{
		prefix = body.substr(0, 2);
		body = body.substr(2);

		if (!body.empty() && body[0] == '/')
		{
			absolute = true;
			body.erase(0, 1);
		}
	}
	else if (!body.empty() && body[0] == '/')
	{
		absolute = true;
		body.erase(0, 1);
	}

	const std::size_t sep = body.find_last_of('/');

	if (sep == StdString::npos)
		return absolute ? String{ prefix + "/" } : String{ "." };

	return String{ prefix + (absolute ? "/" : "") + body.substr(0, sep) };
}

namespace
{
	// Split a normalized path into its root ("C:", "/", "//server" style
	// prefixes stay attached conceptually) and its plain segments.
	std::vector<StdString> segments_of(const StdString& normalized)
	{
		StdString body = normalized;

		if (body.size() >= 2 && body[0] == '/' && body[1] == '/')
		{
			// UNC: keep "//server" as a single leading segment.
			const std::size_t next = body.find('/', 2);

			if (next == StdString::npos)
				return { body };

			std::vector<StdString> segs{ body.substr(0, next) };
			body = body.substr(next + 1);

			std::size_t pos = 0;

			while (pos <= body.size())
			{
				const std::size_t end = body.find('/', pos);
				StdString part = body.substr(pos,
					end == StdString::npos ? StdString::npos : end - pos);

				if (!part.empty())
					segs.push_back(std::move(part));

				if (end == StdString::npos)
					break;

				pos = end + 1;
			}

			return segs;
		}

		std::vector<StdString> segs;
		std::size_t pos = 0;

		if (body.size() >= 2
			&& ((body[0] >= 'A' && body[0] <= 'Z') || (body[0] >= 'a' && body[0] <= 'z'))
			&& body[1] == ':')
		{
			segs.push_back(body.substr(0, 2)); // drive prefix as its own segment
			pos = 2;
		}

		if (pos < body.size() && body[pos] == '/')
		{
			if (segs.empty())
				segs.push_back("/");
			else
				segs[0] += '/';
			++pos;
		}

		while (pos <= body.size())
		{
			const std::size_t end = body.find('/', pos);
			StdString part = body.substr(pos,
				end == StdString::npos ? StdString::npos : end - pos);

			if (!part.empty())
				segs.push_back(std::move(part));

			if (end == StdString::npos)
				break;

			pos = end + 1;
		}

		return segs;
	}
}

CESL::String CESL::path::relative(const String& from, const String& to)
{
	const StdString f = normalize(from).s_str();
	const StdString t = normalize(to).s_str();

	const bool f_abs = is_absolute(String{ f });
	const bool t_abs = is_absolute(String{ t });

	// Different absoluteness never mixes.
	if (f_abs != t_abs)
		return String{ t };

	const auto a = segments_of(f);
	const auto b = segments_of(t);

	// The root segment (drive, "/", "//server") must match.
	if (!a.empty() && !b.empty())
	{
		const bool a_root = a[0].size() >= 1
			&& (a[0] == "/" || a[0].back() == ':' || a[0].back() == '/'
				|| (a[0].size() >= 2 && a[0][0] == '/' && a[0][1] == '/'));

		if (a_root && a[0] != b[0])
			return String{ t };
	}

	std::size_t common = 0;

	while (common < a.size() && common < b.size() && a[common] == b[common])
		++common;

	StdString result;

	for (std::size_t i = common; i < a.size(); ++i)
	{
		if (!result.empty())
			result += '/';

		result += "..";
	}

	for (std::size_t i = common; i < b.size(); ++i)
	{
		if (!result.empty())
			result += '/';

		result += b[i];
	}

	return String{ result.empty() ? "." : result };
}
