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

#ifndef CESL_METHOD_H_
#define CESL_METHOD_H_

#include "cppString.h"

namespace CESL
{
	void reverse_string(String& str);

	void reverse_string_to(String& str, String& result);
	void reverse_string_to(String&& str, String& result) noexcept;

	void copy_to(String& str, String& result);
	void copy_to(String&& str, String& result) noexcept;

	void move_to(String& str, String& result);
	void move_to(String&& str, String& result) noexcept;

	void fill_with(String& str, char ch);

	void fill(String& str, char ch, std::size_t count);

	void remove_prefix(String& str, const String& prefix);
	void remove_suffix(String& str, const String& suffix);

	// ---- text utilities ----

	// Concatenate parts with a separator between them.
	String join(const std::vector<String>& parts, const String& separator);
	String join(const std::vector<String>& parts, char separator);

	// Split on '\n', "\r\n" or '\r'. A trailing newline does not produce an empty last line.
	std::vector<String> split_lines(const String& str);

	// Pad to width characters (UTF-8 aware). No-op when already wide enough.
	void pad_left(String& str, std::size_t width, char fill = ' ');
	void pad_right(String& str, std::size_t width, char fill = ' ');

	// Uppercase the first ASCII letter and lowercase the rest.
	void capitalize(String& str);

	// Swap ASCII letter case.
	void swap_case(String& str);

	// Replace the first occurrence. Throws Invalid_Argument when from is empty.
	void replace_first(String& str, const String& from, const String& to);

	// ---- file I/O ----

	// Read the whole file as bytes. Throws Invalid_Operation when the file cannot be opened.
	String read_file(const StdString& path);
	std::vector<String> read_lines(const StdString& path);

	// Write (or append) bytes to a file. Throws Invalid_Operation when the file cannot be opened.
	void write_file(const StdString& path, const String& data, bool append = false);

	// ---- random ----

	// Random string of the given length drawn from charset
	// (default: A-Z a-z 0-9). Throws Invalid_Argument when charset is empty.
	String generate_random(std::size_t length, const String& charset =
		"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");

	// ---- case-insensitive conveniences (ASCII only) ----

	bool icontains(const String& str, const String& sub);
	bool istarts_with(const String& str, const String& prefix);
	bool iends_with(const String& str, const String& suffix);

	// ---- splitting ----

	// Split on every occurrence of ANY character in delimiters.
	// Consecutive delimiters produce empty fields; a trailing delimiter produces no trailing empty field.
	std::vector<String> split_by_any(const String& str, const String& delimiters);

	// ---- pattern matching ----

	// Shell-style wildcard match: '*' matches any run (including empty), '?' matches exactly one char.
	// All other characters must match literally.
	bool wildcard_match(const String& str, const String& pattern);

	// ---- case style conversions ----

	// "HelloWorld" / "hello-world" / "Hello World" -> "hello_world"
	void to_snake_case(String& str);
	// "HelloWorld" / "hello_world" / "Hello World" -> "hello-world"
	void to_kebab_case(String& str);
	// "hello_world" / "hello-world" / "Hello World" -> "helloWorld"
	void to_camel_case(String& str);
	// "hello_world" / "hello-world" / "hello world" -> "HelloWorld"
	void to_pascal_case(String& str);

	// ---- JSON ----

	namespace json
	{
		// Escape for embedding in a JSON string literal: " \ \b \f \n \r \t
		// and control characters below 0x20 (as \u00XX). Other bytes pass through unchanged.
		String escape(const String& text);

		// Inverse of escape. Handles \uXXXX including UTF-16 surrogate pairs.
		// Throws Invalid_Conversion on malformed escape sequences.
		String unescape(const String& text);
	}

	// ---- CSV ----

	namespace csv
	{
		// Quote and escape a single field per RFC 4180 when it contains , " CR or LF.
		String escape(const String& field);

		// Parse one CSV line: quoted fields may contain commas and doubled quotes.
		// Throws Invalid_Conversion on an unterminated quote.
		std::vector<String> split(const String& line);
	}

	// ---- statistics ----

	// Number of whitespace-separated words. A run of CJK characters counts as one word
	// because no space is required between them.
	std::size_t word_count(const String& str);

	// Levenshtein edit distance measured in characters (UTF-8 aware).
	std::size_t levenshtein(const String& a, const String& b);

	// 1.0 for identical strings, 0.0 for completely different ones.
	// Empty vs empty is 1.0; empty vs non-empty is 0.0.
	double similarity(const String& a, const String& b);

	// Longest common prefix of all parts, cut on a UTF-8 boundary. Empty input -> "".
	String longest_common_prefix(const std::vector<String>& parts);

	// ---- layout ----

	// Greedy word wrap at width characters (UTF-8 aware). Existing newlines are kept;
	// words longer than the width are left intact on their own line.
	std::vector<String> wrap(const String& str, std::size_t width);

	// Prefix every non-empty line with prefix.
	void indent(String& str, const String& prefix);

	// Group the integer part with sep: 1234567 -> "1,234,567". Keeps a leading '-'.
	String thousands_sep(long long value, char sep = ',');

	// Human readable byte size: 512 -> "512 B", 1536 -> "1.5 KB", 1048576 -> "1 MB".
	String human_size(unsigned long long bytes);

	// Replace every "{{key}}" in tmpl using vars. Unknown placeholders are left untouched.
	String render(const String& tmpl, const std::map<String, String>& vars);

	// Split at the first (or last) occurrence of delimiter.
	// When the delimiter is absent the whole string goes to first and second is empty.
	std::pair<String, String> split_pair(const String& str,
		const String& delimiter, bool first = true);

	// ---- convenience ----

	// Cut the string to at most max_chars characters (UTF-8 aware), appending
	// ellipsis when anything was removed. The ellipsis is included in max_chars.
	void truncate(String& str, std::size_t max_chars, const String& ellipsis = "...");

	// URL-friendly slug: lowercase, spaces/underscores -> '-', drop everything
	// outside [a-z0-9-], collapse repeated '-', trim leading/trailing '-'.
	void slug(String& str);

	// Split into chunks of size characters (UTF-8 aware; the last chunk may be shorter).
	// Throws Invalid_Argument when size is zero.
	std::vector<String> chunk(const String& str, std::size_t size);

	// Parse a boolean: "true/1/yes/on/y/t" and "false/0/no/off/n/f", case-insensitive.
	// Throws Invalid_Conversion on anything else.
	bool to_bool(const String& str);

	// ---- string distance & diff helpers ----

	// Positional difference count; strings must have equal UTF-8 character
	// counts, otherwise Invalid_Argument is thrown.
	std::size_t hamming(const String& a, const String& b);

	// Longest shared leading/trailing part (never cuts a UTF-8 sequence).
	String common_prefix(const String& a, const String& b);
	String common_suffix(const String& a, const String& b);

	// ---- formatting ----

	// 90061 -> "1d 1h 1m 1s". Zero becomes "0s".
	String human_duration(unsigned long long seconds);

	// Roman numerals for 1..3999 (throws Invalid_Argument outside that range).
	// from_roman accepts uppercase and lowercase, throws Invalid_Conversion
	// on malformed input such as "IIII" or "VX".
	String to_roman(int value);
	int from_roman(const String& text);

	// ---- HTML ----

	namespace html
	{
		// Escape & < > " ' as &amp; &lt; &gt; &quot; &#39;.
		String escape(const String& text);

		// Decode named entities (amp lt gt quot apos nbsp) and numeric
		// entities (&#65; / &#x41;) to UTF-8. Throws Invalid_Conversion on
		// malformed or out-of-range entities.
		String unescape(const String& text);
	}

	// ---- more text tools ----

	// Capitalize the first letter of every word, lowercase the rest.
	void title_case(String& str);

	// Pad both sides so the result is width UTF-8 characters wide;
	// the extra character (when odd) goes to the right.
	String center(const String& str, std::size_t width, char fill = ' ');

	// Replace tabs with spaces, honoring column positions.
	void expand_tabs(String& str, std::size_t tab_size = 8);

	// Reverse the order of whitespace-separated words ("one two" -> "two one").
	void reverse_words(String& str);

	// UTF-8 character n-grams; throws Invalid_Argument when n is zero.
	std::vector<String> ngrams(const String& str, std::size_t n);

	// True when the string reads the same forwards and backwards (UTF-8 aware,
	// case-sensitive). Empty strings count as palindromes.
	bool is_palindrome(const String& str) noexcept;

	// American Soundex phonetic code (letter + 3 digits, e.g. "Robert" -> "R163").
	// Throws Invalid_Argument when the string has no ASCII letters.
	String soundex(const String& str);

	// Random RFC 4122 version-4 UUID, e.g. "550e8400-e29b-41d4-a716-446655440000"
	// (always passes validate::is_uuid).
	String uuid_v4();

	// ---- more convenience (3.2) ----

	// Remove the longest run of leading whitespace shared by every non-empty
	// line. Useful for embedded multi-line literals.
	void dedent(String& str);

	// Collapse runs of the same character into one. With an empty chars set
	// every repeated character is collapsed ("aaab  bb" -> "ab b");
	// otherwise only characters listed in chars are collapsed.
	void squeeze(String& str, const String& chars = "");

	// Number of non-overlapping occurrences of needle.
	// Throws Invalid_Argument when needle is empty.
	std::size_t count(const String& str, const String& needle);

	// True when both strings contain the same character multiset.
	// Byte-level comparison: valid UTF-8 inputs compare per character.
	bool is_anagram(const String& a, const String& b, bool ignore_case = false);

	// Sorensen-Dice bigram similarity, 0.0..1.0 (UTF-8 aware).
	// Two strings shorter than two characters score 1.0 when equal, else 0.0.
	double dice_coefficient(const String& a, const String& b);

	// ---- diff ----

	// One entry of a line diff: ' ' context, '-' only in old, '+' only in new.
	struct DiffLine
	{
		char tag;
		String text;
	};

	// LCS-based line diff. The result replays old_text into new_text:
	// drop every '-' line, keep every ' ' line, insert every '+' line.
	std::vector<DiffLine> diff_lines(const String& old_text, const String& new_text);

	// Standard unified diff text built from diff_lines(). Returns an empty
	// string when the two texts are identical. context is the number of
	// unchanged lines kept around each change block.
	String unified_diff(const String& old_text, const String& new_text,
		std::size_t context = 3,
		const String& old_name = "a", const String& new_name = "b");

	// ---- padding / repetition (never truncate) ----

	// Justify to a minimum byte width. center() is available above for
	// centering; these two cover the left/right cases.
	String ljust(const String& str, std::size_t width, char fill = ' ');
	String rjust(const String& str, std::size_t width, char fill = ' ');

	// Repeat a string count times; count == 0 yields an empty string.
	String repeat(const String& str, std::size_t count);
}

#endif
