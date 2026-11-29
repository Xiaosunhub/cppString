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

#ifndef CPPSTRING_STRCCT_H_
#define CPPSTRING_STRCCT_H_

#include "cppString.h"

#include <concepts>
#include <cstddef>
#include <ranges>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

// strcct - "stringconcept": compile-time concepts and traits that describe
// string-like types, plus small generic helpers constrained by them.
//
// Concepts:
//   char_type           any character type (char, wchar_t, char8_t/16/32, ...)
//   byte_char_type      narrow byte-oriented character (char, signed char, unsigned char)
//   byte_range          contiguous range of byte_char_type
//   string_like         byte_range (std::string, std::string_view, cppString,
//                       std::vector<char>, std::array<char, N>, char[N], ...)
//   string_object_like  string_like owning or viewing its bytes through size()/data()
//   string_view_like    string_like with trivially-copyable view semantics
//   appendable          has append(const char*, std::size_t) returning a reference
//   stream_outputable   writable to std::ostream via operator<<
//   stream_inputable    readable from std::istream via operator>>
//   to_string_convertible accepted by std::to_string
//
// Runtime helpers (all constrained, all header-only):
//   concat(parts...)    join any number of string_like parts, no separator
//   join(sep, parts...) join parts with a string_like separator
//   to_view(s)          read-only std::string_view over s (trailing NUL of a
//                       char[N] literal is dropped)
//   byte_size(s)        number of bytes s would contribute

namespace cppstr::strcct
{
	// ---- character concepts ----

	// Any character type the standard library recognizes.
	template <class T>
	concept char_type =
		std::same_as<T, char> ||
		std::same_as<T, signed char> ||
		std::same_as<T, unsigned char> ||
		std::same_as<T, wchar_t> ||
		std::same_as<T, char8_t> ||
		std::same_as<T, char16_t> ||
		std::same_as<T, char32_t>;

	// Narrow byte-oriented character: exactly the element types a
	// std::string_view can point into.
	template <class T>
	concept byte_char_type =
		std::same_as<T, char> ||
		std::same_as<T, signed char> ||
		std::same_as<T, unsigned char>;

	// Contiguous range whose elements are narrow bytes.
	template <class T>
	concept byte_range =
		std::ranges::contiguous_range<T> &&
		byte_char_type<std::ranges::range_value_t<T>>;

	// ---- string concepts ----

	// Anything that can be read byte-wise: containers, views and arrays.
	// References (e.g. decltype("abc") = const char(&)[4]) are unwrapped.
	template <class T>
	concept string_like = byte_range<std::remove_cvref_t<T>>;

	// string_like with the object protocol size()/data()
	// (std::string, std::string_view, cppString, std::vector<char>, ...).
	template <class T>
	concept string_object_like =
		string_like<T> &&
		requires(const std::remove_cvref_t<T> t)
		{
			t.size();
			t.data();
		};

	// string_like with view semantics: cheap to copy, never owns.
	template <class T>
	concept string_view_like =
		string_like<T> &&
		std::is_trivially_copyable_v<std::remove_cvref_t<T>>;

	// ---- protocol concepts ----

	// Has append(const char*, count) returning a reference to itself.
	template <class T>
	concept appendable =
		requires(T t, const char* data, std::size_t count)
		{
			{ t.append(data, count) } -> std::same_as<T&>;
		};

	// Writable to std::ostream.
	template <class T>
	concept stream_outputable =
		requires(std::ostream& os, const T& value)
		{
			{ os << value } -> std::same_as<std::ostream&>;
		};

	// Readable from std::istream.
	template <class T>
	concept stream_inputable =
		requires(std::istream& is, T& value)
		{
			{ is >> value } -> std::same_as<std::istream&>;
		};

	// Accepted by std::to_string (arithmetic types).
	template <class T>
	concept to_string_convertible =
		requires(const T& value)
		{
			{ std::to_string(value) } -> std::same_as<String>;
		};

	// ---- traits ----

	// Element character type of a string_like.
	template <string_like S>
	using char_t = std::ranges::range_value_t<S>;

	template <class T>
	inline constexpr bool is_string_like_v       = string_like<T>;
	template <class T>
	inline constexpr bool is_string_object_like_v = string_object_like<T>;
	template <class T>
	inline constexpr bool is_string_view_like_v  = string_view_like<T>;
	template <class T>
	inline constexpr bool is_byte_range_v        = byte_range<T>;
	template <class T>
	inline constexpr bool is_appendable_v        = appendable<T>;
	template <class T>
	inline constexpr bool is_stream_outputable_v = stream_outputable<T>;
	template <class T>
	inline constexpr bool is_stream_inputable_v  = stream_inputable<T>;
	template <class T>
	inline constexpr bool is_to_string_convertible_v = to_string_convertible<T>;

	// ---- runtime helpers ----

	namespace detail
	{
		// Read-only byte view over any string_like. Array literals keep their
		// trailing NUL bytes out of the view, containers keep everything.
		template <string_like S>
		constexpr std::string_view as_bytes(const S& value) noexcept
		{
			if constexpr (std::is_array_v<S>)
			{
				std::string_view view(std::data(value), std::size(value));

				while (!view.empty() && view.back() == '\0')
					view.remove_suffix(1);

				return view;
			}
			else
			{
				return std::string_view(std::data(value), std::size(value));
			}
		}

		// Slow paths live in strcct.cpp; templates only collect bytes.
		void append_bytes(cppString& out, std::string_view bytes) noexcept;
		void append_separator(cppString& out, std::string_view sep, bool& first) noexcept;
	}

	// Read-only view over s. For char[N] the trailing NUL is dropped,
	// so to_view("abc").size() is 3.
	template <string_like S>
	constexpr std::string_view to_view(const S& s) noexcept
	{
		return detail::as_bytes(s);
	}

	// Number of bytes s contributes.
	template <string_like S>
	constexpr std::size_t byte_size(const S& s) noexcept
	{
		return to_view(s).size();
	}

	// Concatenate any number of string_like parts, no separator.
	template <string_like... Parts>
	cppString concat(const Parts&... parts)
	{
		cppString out;
		out.reserve((std::size_t{ 0 } + ... + byte_size(parts)));

		(detail::append_bytes(out, detail::as_bytes(parts)), ...);

		return out;
	}

	// Concatenate parts with sep inserted between them.
	// At least one part is required; a single part is returned verbatim.
	template <string_like Sep, string_like... Parts>
		requires (sizeof...(Parts) >= 1)
	cppString join(const Sep& sep, const Parts&... parts)
	{
		cppString out;
		bool first = true;
		out.reserve((std::size_t{ 0 } + ... + byte_size(parts)) +
			byte_size(sep) * sizeof...(Parts));

		((detail::append_separator(out, detail::as_bytes(sep), first),
			detail::append_bytes(out, detail::as_bytes(parts))), ...);

		return out;
	}
}

#endif
