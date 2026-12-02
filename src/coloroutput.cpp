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
// OUT OF IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include "coloroutput.h"

#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <ostream>
#include <string>
#include <vector>

#if defined(_WIN32)
#   ifndef NOMINMAX
#       define NOMINMAX
#   endif
#   include <windows.h>
#endif

namespace cppstr::coloroutput
{
	namespace
	{
		using Bytes = std::string;

		bool env_flag(const char* name)
		{
#if defined(_WIN32)
			// std::getenv triggers the MSVC unsafe warning in every consumer
			// of this header; _dupenv_s is the warning-free equivalent.
			char* buffer = nullptr;
			std::size_t size = 0;
			if (_dupenv_s(&buffer, &size, name) != 0 || buffer == nullptr)
				return false;
			const bool result = buffer[0] != '\0';
			std::free(buffer);
			return result;
#else
			const char* value = std::getenv(name);
			return value != nullptr && value[0] != '\0';
#endif
		}

		bool initial_enabled()
		{
			if (env_flag("FORCE_COLOR")) return true;
			if (env_flag("NO_COLOR")) return false;
			return true;
		}

		std::atomic<bool> g_enabled{initial_enabled()};

		int clamp_byte(int value)
		{
			return std::clamp(value, 0, 255);
		}

		Bytes sgr(const std::vector<int>& codes)
		{
			if (codes.empty()) return Bytes{};
			Bytes out = "\x1b[";
			for (std::size_t i = 0; i < codes.size(); ++i)
			{
				if (i != 0) out.push_back(';');
				out += std::to_string(codes[i]);
			}
			out.push_back('m');
			return out;
		}

		void append_styles(std::vector<int>& codes,
			std::initializer_list<Style> styles)
		{
			for (Style style : styles)
				codes.push_back(static_cast<int>(style));
		}

		void append_colors(std::vector<int>& codes, Color foreground,
			Color background)
		{
			const int fg = static_cast<int>(foreground);
			const int bg = static_cast<int>(background);
			if (fg >= 0)
				codes.push_back(fg < 8 ? 30 + fg : 90 + (fg - 8));
			if (bg >= 0)
				codes.push_back(bg < 8 ? 40 + bg : 100 + (bg - 8));
		}

		cppString wrap(const cppString& text, const Bytes& code)
		{
			if (!enabled() || code.empty() || static_cast<String>(text).empty())
				return text;
			return cppString(code + static_cast<String>(text) + "\x1b[0m");
		}
	}

	bool enabled() noexcept
	{
		return g_enabled.load(std::memory_order_relaxed);
	}

	void set_enabled(bool value) noexcept
	{
		g_enabled.store(value, std::memory_order_relaxed);
	}

	bool enable_windows_virtual_terminal() noexcept
	{
#if defined(_WIN32)
		bool updated = false;
		const HANDLE handles[] = {GetStdHandle(STD_OUTPUT_HANDLE),
			GetStdHandle(STD_ERROR_HANDLE)};
		for (HANDLE handle : handles)
		{
			if (handle == INVALID_HANDLE_VALUE || handle == nullptr) continue;
			DWORD mode = 0;
			if (!GetConsoleMode(handle, &mode)) continue;
			if ((mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0)
			{
				updated = true;
				continue;
			}
			if (SetConsoleMode(handle,
				mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0)
				updated = true;
		}
		return updated;
#else
		return true;
#endif
	}

	cppString reset()
	{
		return cppString("\x1b[0m");
	}

	cppString prefix(Color foreground, Color background,
		std::initializer_list<Style> styles)
	{
		std::vector<int> codes;
		append_styles(codes, styles);
		append_colors(codes, foreground, background);
		return cppString(sgr(codes));
	}

	cppString prefix_rgb(int r, int g, int b, Color background,
		std::initializer_list<Style> styles)
	{
		std::vector<int> codes;
		append_styles(codes, styles);
		codes.push_back(38);
		codes.push_back(2);
		codes.push_back(clamp_byte(r));
		codes.push_back(clamp_byte(g));
		codes.push_back(clamp_byte(b));
		append_colors(codes, Color::Default, background);
		return cppString(sgr(codes));
	}

	cppString prefix256(int index, Color background,
		std::initializer_list<Style> styles)
	{
		std::vector<int> codes;
		append_styles(codes, styles);
		codes.push_back(38);
		codes.push_back(5);
		codes.push_back(clamp_byte(index));
		append_colors(codes, Color::Default, background);
		return cppString(sgr(codes));
	}

	cppString paint(const cppString& text, Color foreground,
		Color background, std::initializer_list<Style> styles)
	{
		return wrap(text, static_cast<String>(prefix(foreground, background,
			styles)));
	}

	cppString rgb(const cppString& text, int r, int g, int b,
		std::initializer_list<Style> styles)
	{
		return wrap(text, static_cast<String>(prefix_rgb(r, g, b,
			Color::Default, styles)));
	}

	cppString color256(const cppString& text, int index,
		std::initializer_list<Style> styles)
	{
		return wrap(text, static_cast<String>(prefix256(index,
			Color::Default, styles)));
	}

	cppString styled(const cppString& text,
		std::initializer_list<Style> styles)
	{
		return paint(text, Color::Default, Color::Default, styles);
	}

	cppString red(const cppString& text)
	{
		return paint(text, Color::Red);
	}

	cppString green(const cppString& text)
	{
		return paint(text, Color::Green);
	}

	cppString yellow(const cppString& text)
	{
		return paint(text, Color::Yellow);
	}

	cppString blue(const cppString& text)
	{
		return paint(text, Color::Blue);
	}

	cppString magenta(const cppString& text)
	{
		return paint(text, Color::Magenta);
	}

	cppString cyan(const cppString& text)
	{
		return paint(text, Color::Cyan);
	}

	cppString white(const cppString& text)
	{
		return paint(text, Color::White);
	}

	cppString gray(const cppString& text)
	{
		return paint(text, Color::BrightBlack);
	}

	cppString bold(const cppString& text)
	{
		return styled(text, {Style::Bold});
	}

	cppString underline(const cppString& text)
	{
		return styled(text, {Style::Underline});
	}

	std::ostream& write(std::ostream& stream, const cppString& text,
		Color foreground, Color background,
		std::initializer_list<Style> styles)
	{
		stream << static_cast<String>(paint(text, foreground, background,
			styles));
		return stream;
	}
}
