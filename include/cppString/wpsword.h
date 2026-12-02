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

#ifndef CPPSTRING_WPSWORD_H_
#define CPPSTRING_WPSWORD_H_

#include "cppString.h"

#include <cstddef>
#include <vector>

// wpsword - read WPS Writer / Word documents without third-party dependencies.
//
// Scope (OOXML "WordprocessingML" core subset, as produced by WPS Office and
// Microsoft Word):
//   * Read .docx / .wps packages that use the OOXML ZIP container: ZIP central
//     directory, stored + deflate entries, CRC-32 verification.
//   * Extract body paragraphs and tables from word/document.xml, including
//     run-level bold / italic / underline marks, tab and line-break markers,
//     and paragraph styles (headings, quotes, lists, code).
//   * Decode XML character entities into UTF-8 text.
//   * Export the document as plain text or Markdown (GFM tables).
//
// Legacy binary .doc / .wps (OLE2 compound files) and encrypted packages are
// outside the scope and throw Invalid_Format with a descriptive message.
// All byte containers are binary-safe cppString / String values.

namespace cppstr::wpsword
{
	// One styled fragment inside a paragraph.
	struct CPPSTRING_EXPORT Run
	{
		cppString text{};
		bool bold = false;
		bool italic = false;
		bool underline = false;

		[[nodiscard]] cppString markdown() const;
	};

	enum class ParagraphKind
	{
		Normal,
		Heading1,
		Heading2,
		Heading3,
		Heading4,
		Heading5,
		Heading6,
		Quote,
		ListBullet,
		ListNumber,
		Code
	};

	struct CPPSTRING_EXPORT Paragraph
	{
		ParagraphKind kind = ParagraphKind::Normal;
		cppString style{};
		std::vector<Run> runs{};

		// Concatenation of every run, without Markdown decoration.
		[[nodiscard]] cppString text() const;
		[[nodiscard]] cppString markdown() const;
	};

	struct CPPSTRING_EXPORT Table
	{
		std::vector<std::vector<cppString>> rows{};

		[[nodiscard]] std::size_t row_count() const noexcept { return rows.size(); }
		[[nodiscard]] std::size_t column_count() const noexcept;
		[[nodiscard]] cppString markdown() const;
	};

	struct CPPSTRING_EXPORT Block
	{
		enum class Kind { Paragraph, Table };

		Kind kind = Kind::Paragraph;
		Paragraph paragraph{};
		Table table{};
	};

	class CPPSTRING_EXPORT Document
	{
		std::vector<Block> m_blocks{};

	public:
		Document() = default;

		void append_paragraph(Paragraph paragraph);
		void append_table(Table table);
		void clear() noexcept;

		[[nodiscard]] std::size_t block_count() const noexcept { return m_blocks.size(); }
		[[nodiscard]] const Block& block(std::size_t index) const;
		[[nodiscard]] std::vector<Paragraph> paragraphs() const;

		// Paragraphs separated by a blank line; table cells by tabs.
		[[nodiscard]] cppString to_text() const;
		// CommonMark-flavoured output with GFM tables.
		[[nodiscard]] cppString to_markdown() const;

		// Binary-safe package parsing. bytes must be a .docx / .wps OOXML ZIP.
		[[nodiscard]] static Document parse(const cppString& bytes);
		// File convenience wrapper. Throws Invalid_Operation on read failure.
		[[nodiscard]] static Document load(const String& path);
	};

	// True when the bytes start with a ZIP local-header / empty-archive marker.
	[[nodiscard]] bool is_ooxml_package(const cppString& bytes) noexcept;

	// Local name of a paragraph style (e.g. "Heading 2", "标题 2", "2").
	// Unknown styles map to ParagraphKind::Normal.
	[[nodiscard]] ParagraphKind kind_from_style(const cppString& style);
}

#endif
