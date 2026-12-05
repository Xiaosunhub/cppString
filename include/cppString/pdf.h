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

#ifndef CPPSTRING_PDF_H_
#define CPPSTRING_PDF_H_

#include "cppString.h"

#include <cstddef>
#include <map>
#include <utility>
#include <vector>

// pdf - read and edit PDF documents without third-party dependencies.
//
// Scope (PDF 1.4 - 1.7 core subset, as produced by WPS Office, Microsoft
// Word and most PDF writers):
//   * Parse the cross-reference table (classic `xref` keyword form and the
//     PDF 1.5 cross-reference *stream* form, including compressed object
//     streams).
//   * Inflate FlateDecode streams (RFC 1951, implemented here).
//   * Walk the page tree and extract text from page content streams
//     (Tj / TJ / ' / " operators). Strings are decoded through the font's
//     ToUnicode CMap when present (covers CJK PDFs), otherwise via a
//     built-in Windows-1252 / Latin-1 mapping; UTF-16BE strings with a
//     byte-order mark are recognised directly.
//   * Expose the full indirect-object graph for editing: dictionaries,
//     arrays, streams and references can be inspected and modified, new
//     objects and pages can be appended, and document info entries
//     (title, author, ...) can be changed.
//   * Serialize the edited document back to a valid PDF file with a
//     freshly built cross-reference table.
//
// Encrypted PDFs are outside the scope and throw Invalid_Format with a
// descriptive message. All byte containers are binary-safe
// cppString / String values.

namespace cppstr::pdf
{
	// An indirect object reference, e.g. "12 0 R".
	struct CPPSTRING_EXPORT Ref
	{
		int number = 0;
		int generation = 0;

		bool operator==(const Ref&) const = default;
	};

	// A PDF value: null / boolean / number / string / name / array /
	// dictionary / stream / indirect reference. Dictionaries keep their
	// insertion order so round-trips stay stable.
	class CPPSTRING_EXPORT Object
	{
	public:
		enum class Kind
		{
			Null,
			Boolean,
			Integer,
			Real,
			String,
			Name,
			Array,
			Dictionary,
			Stream,
			Reference
		};

		Object();

		static Object boolean(bool value);
		static Object integer(long long value);
		static Object real(double value);
		static Object string(cppString value);
		static Object name(cppString value);
		static Object make_array();
		static Object dictionary();
		static Object stream(Object dict, cppString data);
		static Object reference(Ref target);

		[[nodiscard]] Kind kind() const noexcept;
		[[nodiscard]] bool is_null() const noexcept;
		[[nodiscard]] bool is_boolean() const noexcept;
		[[nodiscard]] bool is_integer() const noexcept;
		[[nodiscard]] bool is_real() const noexcept;
		[[nodiscard]] bool is_number() const noexcept;
		[[nodiscard]] bool is_string() const noexcept;
		[[nodiscard]] bool is_name() const noexcept;
		[[nodiscard]] bool is_array() const noexcept;
		[[nodiscard]] bool is_dictionary() const noexcept;
		[[nodiscard]] bool is_stream() const noexcept;
		[[nodiscard]] bool is_reference() const noexcept;

		bool as_boolean() const;
		long long as_integer() const;
		double as_real() const;
		const cppString& as_string() const;
		const cppString& as_name() const;
		Ref as_reference() const;

		// Array access. Throws Invalid_Operation on non-arrays.
		std::vector<Object>& array();
		[[nodiscard]] const std::vector<Object>& array() const;
		Object& at(std::size_t index);
		[[nodiscard]] const Object& at(std::size_t index) const;
		void push_back(Object value);

		// Dictionary access. Throws Invalid_Operation on non-dictionaries
		// (and non-streams for stream_dict()).
		const Object* find(const cppString& key) const;
		Object& operator[](const cppString& key);
		bool erase(const cppString& key);
		[[nodiscard]] std::size_t size() const;
		[[nodiscard]] bool contains(const cppString& key) const;

		// Ordered key/value pairs of a dictionary (keys keep their '/').
		// Throws Invalid_Operation on non-dictionaries.
		[[nodiscard]] const std::vector<std::pair<cppString, Object>>&
			entries() const;


		// Stream access.
		Object& stream_dict();
		[[nodiscard]] const Object& stream_dict() const;
		[[nodiscard]] const cppString& stream_data() const;
		void set_stream_data(cppString data);

	private:
		Kind kind_ = Kind::Null;
		bool bool_ = false;
		long long integer_ = 0;
		double real_ = 0.0;
		cppString text_{};
		std::vector<Object> items_{};
		std::vector<std::pair<cppString, Object>> entries_{};
		Ref ref_{};
	};

	// A parsed (or freshly created) PDF document. The whole indirect-object
	// graph is editable; save() rebuilds the file and its xref table.
	class CPPSTRING_EXPORT Document
	{
	public:
		// Parses a PDF byte string. Throws Invalid_Format on damaged or
		// unsupported (encrypted) files.
		static Document parse(const cppString& bytes);

		// A minimal empty document (catalog + page tree, no pages).
		static Document create();

		[[nodiscard]] std::size_t page_count() const;

		// Extracted text of one page (0-based index). Throws
		// Invalid_Argument when the index is out of range.
		[[nodiscard]] cppString page_text(std::size_t index) const;

		// Object-graph access for editing. object() returns nullptr when
		// the number is absent; the non-const overload only sees objects
		// that already exist (use add_object to introduce new ones).
		[[nodiscard]] const Object* object(int number) const;
		Object* object(int number);
		[[nodiscard]] const Object* object(const Ref& ref) const;
		Object* object(const Ref& ref);
		Ref add_object(Object value);

		// Appends a simple text page (Helvetica, Letter media box, one
		// line per '\n' in the text) and returns the new page reference.
		Ref append_page(const cppString& text);

		// Document info dictionary (trailer /Info). Missing entries are
		// created on demand; set_info stores a text string value.
		Object& info();
		[[nodiscard]] const Object* info() const;
		void set_info(const cppString& key, const cppString& value);
		[[nodiscard]] cppString info_value(const cppString& key) const;

		// Catalog dictionary (trailer /Root) for advanced editing.
		Object& catalog();
		[[nodiscard]] const Object* catalog() const;

		// Serializes the document: header, objects, xref table, trailer.
		[[nodiscard]] cppString save() const;

	private:
		Document() = default;

		struct Entry
		{
			int generation = 0;
			bool in_use = false;
			Object value{};
		};

		struct Font_Cache;

		[[nodiscard]] const Object* resolve(const Ref& ref) const;
		Object* resolve(const Ref& ref);
		void store_object(int number, int generation, Object value);
		[[nodiscard]] cppString decoded_stream(const Object& stream) const;
		void expand_object_stream(const Object& stream);
		void collect_pages(const Ref& ref, const Object& node,
			const Object& inherited,
			std::vector<std::pair<Ref, Object>>& out) const;
		[[nodiscard]] std::vector<std::pair<Ref, Object>> pages() const;
		[[nodiscard]] Font_Cache build_font(const Object& font) const;

		// number -> entry, kept in a node-based map so references into
		// the object graph stay valid while editing.
		std::map<int, Entry> objects_{};
		Object trailer_{};
		Ref catalog_ref_{};
		Ref info_ref_{};
		Ref pages_ref_{};
		Ref body_font_ref_{};
		int next_number_ = 1;
		bool created_ = false; // built via create(), owns its catalog
	};

	// Inflates an RFC 1951 deflate stream (the FlateDecode payload after
	// any /Predictor step, which is caller's concern here).
	CPPSTRING_EXPORT cppString inflate(const cppString& packed);
}

#endif // CPPSTRING_PDF_H_
