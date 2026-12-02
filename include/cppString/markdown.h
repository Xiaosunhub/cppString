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

#ifndef CPPSTRING_MARKDOWN_H_
#define CPPSTRING_MARKDOWN_H_

#include "cppString.h"

#include <cstddef>
#include <vector>

namespace cppstr::wpsword
{
	class Document;
}

// markdown - a small CommonMark-flavoured Markdown reader and renderer.
//
// Supported blocks: ATX headings (1-6), paragraphs, fenced code blocks,
// block quotes, bullet / ordered lists, GFM pipe tables and horizontal rules.
// Supported inlines: emphasis, strong emphasis, code spans, links, images,
// backslash escapes and soft line breaks. Output is available as HTML,
// normalized Markdown or plain text.
//
// `Document::from_wpsword` bridges the 7.7.0 wpsword module so a WPS / Word
// document can be converted to Markdown in one step. No third-party parser
// or renderer is used; malformed input throws Invalid_Format.

namespace cppstr::markdown
{
	enum class InlineKind
	{
		Text,
		Emphasis,
		Strong,
		CodeSpan,
		Link,
		Image,
		LineBreak
	};

	struct CPPSTRING_EXPORT Inline
	{
		InlineKind kind = InlineKind::Text;
		cppString text{};    // literal text / link label / code source
		cppString target{};  // link or image destination
		cppString title{};   // optional link title

		static Inline literal(cppString value);
		static Inline emphasis(cppString value);
		static Inline strong(cppString value);
		static Inline code(cppString value);
		static Inline link(cppString label, cppString target,
			cppString title = cppString{});
		static Inline image(cppString label, cppString target,
			cppString title = cppString{});

		[[nodiscard]] cppString plain() const;
		[[nodiscard]] cppString html() const;
		[[nodiscard]] cppString markdown() const;
	};

	enum class BlockKind
	{
		Paragraph,
		Heading,
		CodeBlock,
		Quote,
		List,
		Table,
		Rule
	};

	struct CPPSTRING_EXPORT Block
	{
		BlockKind kind = BlockKind::Paragraph;
		unsigned level = 0;                       // heading depth (1-6)
		bool ordered = false;                     // ordered list
		cppString info{};                         // fenced-code info string
		cppString code{};                         // fenced-code body
		std::vector<Inline> inlines{};            // paragraph / heading / quote
		std::vector<std::vector<Inline>> items{}; // list items
		std::vector<std::vector<Inline>> rows{};  // table rows
		bool has_header = false;                  // first table row is a header

		[[nodiscard]] cppString plain() const;
		[[nodiscard]] cppString html() const;
		[[nodiscard]] cppString markdown() const;
	};

	class CPPSTRING_EXPORT Document
	{
		std::vector<Block> m_blocks{};

	public:
		Document() = default;

		void append(Block block);
		void clear() noexcept;

		[[nodiscard]] std::size_t block_count() const noexcept { return m_blocks.size(); }
		[[nodiscard]] const Block& block(std::size_t index) const;

		[[nodiscard]] cppString to_text() const;
		[[nodiscard]] cppString to_html() const;
		[[nodiscard]] cppString to_markdown() const;

		// Parse Markdown source into a block document.
		[[nodiscard]] static Document parse(const cppString& text);
		// Convert a parsed WPS / Word document (paragraphs, tables, styles).
		[[nodiscard]] static Document from_wpsword(const cppstr::wpsword::Document& doc);
	};

	// Split text into lines, accepting LF, CRLF and bare CR.
	[[nodiscard]] std::vector<cppString> split_lines(const cppString& text);
	// Escape &, <, > and (for attributes) double quotes for HTML output.
	[[nodiscard]] cppString escape_html(const cppString& text, bool attribute = false);
}

#endif
