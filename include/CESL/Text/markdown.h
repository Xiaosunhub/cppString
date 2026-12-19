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

#ifndef CESL_MARKDOWN_H_
#define CESL_MARKDOWN_H_

#include "cppString.h"

#include <cstddef>
#include <vector>

namespace CESL::wpsword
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

namespace CESL::markdown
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

	struct CESL_EXPORT Inline
	{
		InlineKind kind = InlineKind::Text;
		String text{};    // literal text / link label / code source
		String target{};  // link or image destination
		String title{};   // optional link title

		static Inline literal(String value);
		static Inline emphasis(String value);
		static Inline strong(String value);
		static Inline code(String value);
		static Inline link(String label, String target,
			String title = String{});
		static Inline image(String label, String target,
			String title = String{});

		[[nodiscard]] String plain() const;
		[[nodiscard]] String html() const;
		[[nodiscard]] String markdown() const;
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

	struct CESL_EXPORT Block
	{
		BlockKind kind = BlockKind::Paragraph;
		unsigned level = 0;                       // heading depth (1-6)
		bool ordered = false;                     // ordered list
		String info{};                         // fenced-code info string
		String code{};                         // fenced-code body
		std::vector<Inline> inlines{};            // paragraph / heading / quote
		std::vector<std::vector<Inline>> items{}; // list items
		std::vector<std::vector<Inline>> rows{};  // table rows
		bool has_header = false;                  // first table row is a header

		[[nodiscard]] String plain() const;
		[[nodiscard]] String html() const;
		[[nodiscard]] String markdown() const;
	};

	class CESL_EXPORT Document
	{
		std::vector<Block> m_blocks{};

	public:
		Document() = default;

		void append(Block block);
		void clear() noexcept;

		[[nodiscard]] std::size_t block_count() const noexcept { return m_blocks.size(); }
		[[nodiscard]] const Block& block(std::size_t index) const;

		[[nodiscard]] String to_text() const;
		[[nodiscard]] String to_html() const;
		[[nodiscard]] String to_markdown() const;

		// Parse Markdown source into a block document.
		[[nodiscard]] static Document parse(const String& text);
		// Convert a parsed WPS / Word document (paragraphs, tables, styles).
		[[nodiscard]] static Document from_wpsword(const CESL::wpsword::Document& doc);
	};

	// Split text into lines, accepting LF, CRLF and bare CR.
	[[nodiscard]] std::vector<String> split_lines(const String& text);
	// Escape &, <, > and (for attributes) double quotes for HTML output.
	[[nodiscard]] String escape_html(const String& text, bool attribute = false);
}

#endif
