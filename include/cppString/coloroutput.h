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

#ifndef CPPSTRING_COLOROUTPUT_H_
#define CPPSTRING_COLOROUTPUT_H_

#include "cppString.h"

#include <initializer_list>
#include <iosfwd>

// coloroutput - convenient ANSI SGR colours for console output.
//
// This is the high-level emit side: it builds "\x1b[...m" sequences, honours
// NO_COLOR / FORCE_COLOR and can enable Windows virtual-terminal processing.
// The existing ansi.h remains the low-level side for stripping, measuring and
// padding text that already contains escape sequences.
//
// Example:
//   cppstr::coloroutput::enable_windows_virtual_terminal();
//   std::cout << cppstr::coloroutput::red("error") << '\n';

namespace cppstr::coloroutput
{
	enum class Color
	{
		Default = -1,
		Black = 0,
		Red,
		Green,
		Yellow,
		Blue,
		Magenta,
		Cyan,
		White,
		BrightBlack,
		BrightRed,
		BrightGreen,
		BrightYellow,
		BrightBlue,
		BrightMagenta,
		BrightCyan,
		BrightWhite
	};

	enum class Style
	{
		Bold = 1,
		Dim = 2,
		Italic = 3,
		Underline = 4,
		Blink = 5,
		Reverse = 7,
		Hidden = 8,
		Strike = 9
	};

	// Initialised from NO_COLOR / FORCE_COLOR; set_enabled overrides both.
	CPPSTRING_EXPORT bool enabled() noexcept;
	CPPSTRING_EXPORT void set_enabled(bool value) noexcept;

	// Windows only: turns on ENABLE_VIRTUAL_TERMINAL_PROCESSING for stdout
	// and stderr. Returns true when either handle was updated; on other
	// platforms it is a no-op returning true.
	CPPSTRING_EXPORT bool enable_windows_virtual_terminal() noexcept;

	// Raw SGR pieces. prefix() never depends on the enabled flag.
	CPPSTRING_EXPORT cppString reset();
	CPPSTRING_EXPORT cppString prefix(Color foreground,
		Color background = Color::Default,
		std::initializer_list<Style> styles = {});
	CPPSTRING_EXPORT cppString prefix_rgb(int r, int g, int b,
		Color background = Color::Default,
		std::initializer_list<Style> styles = {});
	CPPSTRING_EXPORT cppString prefix256(int index,
		Color background = Color::Default,
		std::initializer_list<Style> styles = {});

	// Wrapped text. These return the plain text when colour is disabled.
	CPPSTRING_EXPORT cppString paint(const cppString& text, Color foreground,
		Color background = Color::Default,
		std::initializer_list<Style> styles = {});
	CPPSTRING_EXPORT cppString rgb(const cppString& text, int r, int g, int b,
		std::initializer_list<Style> styles = {});
	CPPSTRING_EXPORT cppString color256(const cppString& text, int index,
		std::initializer_list<Style> styles = {});
	CPPSTRING_EXPORT cppString styled(const cppString& text,
		std::initializer_list<Style> styles);

	CPPSTRING_EXPORT cppString red(const cppString& text);
	CPPSTRING_EXPORT cppString green(const cppString& text);
	CPPSTRING_EXPORT cppString yellow(const cppString& text);
	CPPSTRING_EXPORT cppString blue(const cppString& text);
	CPPSTRING_EXPORT cppString magenta(const cppString& text);
	CPPSTRING_EXPORT cppString cyan(const cppString& text);
	CPPSTRING_EXPORT cppString white(const cppString& text);
	CPPSTRING_EXPORT cppString gray(const cppString& text);
	CPPSTRING_EXPORT cppString bold(const cppString& text);
	CPPSTRING_EXPORT cppString underline(const cppString& text);

	// Streams the painted text; returns the stream for chaining.
	CPPSTRING_EXPORT std::ostream& write(std::ostream& stream,
		const cppString& text, Color foreground,
		Color background = Color::Default,
		std::initializer_list<Style> styles = {});
}

#endif
