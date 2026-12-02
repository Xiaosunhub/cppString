// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_

#include "markdown.h"
#include "wpsword.h"

#include <algorithm>
#include <cctype>

namespace cppstr::markdown
{
	namespace
	{
		using Bytes = String;

		void require(bool condition, const char* message)
		{
			if (!condition)
				throw Invalid_Format(message);
		}

		bool is_space(unsigned char ch)
		{
			return ch == ' ' || ch == '\t';
		}

		Bytes trim(const Bytes& text)
		{
			std::size_t begin = 0;
			std::size_t end = text.size();
			while (begin < end && is_space(static_cast<unsigned char>(text[begin])))
				++begin;
			while (end > begin && is_space(static_cast<unsigned char>(text[end - 1])))
				--end;
			return text.substr(begin, end - begin);
		}

		std::vector<Bytes> split_cells(const Bytes& line)
		{
			Bytes body = trim(line);
			if (!body.empty() && body.front() == '|') body.erase(body.begin());
			if (!body.empty() && body.back() == '|') body.pop_back();

			std::vector<Bytes> cells;
			std::size_t start = 0;
			for (std::size_t at = 0; at <= body.size(); ++at)
			{
				if (at == body.size() || body[at] == '|')
				{
					cells.push_back(trim(body.substr(start, at - start)));
					start = at + 1;
				}
			}
			return cells;
		}

		bool is_table_separator(const Bytes& line)
		{
			const std::vector<Bytes> cells = split_cells(line);
			if (cells.empty()) return false;
			for (const Bytes& cell : cells)
			{
				std::size_t at = 0;
				if (at < cell.size() && cell[at] == ':') ++at;
				const std::size_t dashes = at;
				while (at < cell.size() && cell[at] == '-') ++at;
				if (at - dashes < 1) return false;
				if (at < cell.size() && cell[at] == ':') ++at;
				if (at != cell.size()) return false;
			}
			return true;
		}

		bool is_rule(const Bytes& line)
		{
			const Bytes text = trim(line);
			if (text.size() < 3) return false;
			const char mark = text[0];
			if (mark != '-' && mark != '*' && mark != '_') return false;
			return std::all_of(text.begin(), text.end(), [mark](char ch)
			{
				return ch == mark;
			});
		}

		// Attempts to parse "[label](target \"title\")"; `offset` points at
		// either '[' or '!' of an image. Returns the consumed length.
		std::size_t bracket_target(const Bytes& text, std::size_t offset,
			Bytes& label, Bytes& target, Bytes& title)
		{
			std::size_t open = offset;
			if (text[open] == '!')
			{
				if (open + 1 >= text.size() || text[open + 1] != '[') return 0;
				++open;
			}
			const std::size_t label_end = text.find(']', open + 1);
			if (label_end == Bytes::npos || label_end + 1 >= text.size() ||
				text[label_end + 1] != '(')
				return 0;
			const std::size_t close = text.find(')', label_end + 2);
			if (close == Bytes::npos) return 0;

			label = text.substr(open + 1, label_end - open - 1);
			Bytes inside = trim(text.substr(label_end + 2, close - label_end - 2));
			title.clear();
			if (!inside.empty() && inside.back() == '"')
			{
				const std::size_t quote = inside.find('"');
				if (quote != Bytes::npos)
				{
					title = inside.substr(quote + 1, inside.size() - quote - 2);
					inside = trim(inside.substr(0, quote));
				}
			}
			if (inside.size() >= 2 && inside.front() == '<' && inside.back() == '>')
				inside = inside.substr(1, inside.size() - 2);
			target = inside;
			return close + 1 - offset;
		}

		std::vector<Inline> parse_inlines(const Bytes& text)
		{
			std::vector<Inline> result;
			Bytes plain;

			const auto flush = [&]
			{
				if (!plain.empty())
				{
					result.push_back(Inline::literal(cppString(plain)));
					plain.clear();
				}
			};

			for (std::size_t at = 0; at < text.size();)
			{
				const char ch = text[at];
				if (ch == '\\' && at + 1 < text.size())
				{
					plain.push_back(text[at + 1]);
					at += 2;
					continue;
				}
				if (ch == '\n')
				{
					flush();
					result.push_back(Inline{ InlineKind::LineBreak, cppString{},
						cppString{}, cppString{} });
					++at;
					continue;
				}
				if (ch == '`')
				{
					std::size_t count = 1;
					while (at + count < text.size() && text[at + count] == '`') ++count;
					const Bytes fence(count, '`');
					const std::size_t close = text.find(fence, at + count);
					if (close != Bytes::npos)
					{
						flush();
						result.push_back(Inline::code(cppString(
							trim(text.substr(at + count, close - at - count)))));
						at = close + count;
						continue;
					}
				}
				if (ch == '!' || ch == '[')
				{
					Bytes label;
					Bytes target;
					Bytes title;
					const std::size_t used = bracket_target(text, at, label, target, title);
					if (used)
					{
						flush();
						result.push_back(ch == '!' ? Inline::image(cppString(label),
							cppString(target), cppString(title)) :
							Inline::link(cppString(label), cppString(target),
								cppString(title)));
						at += used;
						continue;
					}
				}
				if (ch == '*' || ch == '_')
				{
					const bool strong = at + 1 < text.size() && text[at + 1] == ch;
					const Bytes mark(strong ? 2 : 1, ch);
					const std::size_t close = text.find(mark, at + mark.size());
					if (close != Bytes::npos && close > at + mark.size())
					{
						flush();
						const Bytes body = text.substr(at + mark.size(),
							close - at - mark.size());
						result.push_back(strong ? Inline::strong(cppString(body)) :
							Inline::emphasis(cppString(body)));
						at = close + mark.size();
						continue;
					}
				}
				plain.push_back(ch);
				++at;
			}
			flush();
			return result;
		}

		std::vector<Inline> text_inlines(const Bytes& text)
		{
			return { Inline::literal(cppString(text)) };
		}

		bool starts_block(const Bytes& line)
		{
			const Bytes text = trim(line);
			if (text.empty()) return true;
			if (text[0] == '#' || text[0] == '>' || text[0] == '`' ||
				text[0] == '~' || is_rule(text)) return true;
			if (text.size() >= 2 && (text[1] == '.' || text[1] == ' ') &&
				(std::isdigit(static_cast<unsigned char>(text[0])) ||
				 text[0] == '-' || text[0] == '*' || text[0] == '+'))
				return true;
			return false;
		}
	}

	std::vector<cppString> split_lines(const cppString& text)
	{
		const Bytes source = static_cast<String>(text);
		std::vector<cppString> lines;
		std::size_t start = 0;
		for (std::size_t at = 0; at < source.size();)
		{
			if (source[at] == '\r' || source[at] == '\n')
			{
				lines.push_back(cppString(source.substr(start, at - start)));
				if (source[at] == '\r' && at + 1 < source.size() &&
					source[at + 1] == '\n')
					++at;
				++at;
				start = at;
			}
			else
				++at;
		}
		if (start < source.size())
			lines.push_back(cppString(source.substr(start)));
		return lines;
	}

	cppString escape_html(const cppString& text, bool attribute)
	{
		const Bytes source = static_cast<String>(text);
		Bytes out;
		out.reserve(source.size());
		for (const char ch : source)
		{
			if (ch == '&') out += "&amp;";
			else if (ch == '<') out += "&lt;";
			else if (ch == '>') out += "&gt;";
			else if (attribute && ch == '"') out += "&quot;";
			else out.push_back(ch);
		}
		return cppString(out);
	}

	Inline Inline::literal(cppString value)
	{
		Inline item;
		item.kind = InlineKind::Text;
		item.text = std::move(value);
		return item;
	}

	Inline Inline::emphasis(cppString value)
	{
		Inline item = literal(std::move(value));
		item.kind = InlineKind::Emphasis;
		return item;
	}

	Inline Inline::strong(cppString value)
	{
		Inline item = literal(std::move(value));
		item.kind = InlineKind::Strong;
		return item;
	}

	Inline Inline::code(cppString value)
	{
		Inline item = literal(std::move(value));
		item.kind = InlineKind::CodeSpan;
		return item;
	}

	Inline Inline::link(cppString label, cppString destination, cppString title)
	{
		Inline item = literal(std::move(label));
		item.kind = InlineKind::Link;
		item.target = std::move(destination);
		item.title = std::move(title);
		return item;
	}

	Inline Inline::image(cppString label, cppString destination, cppString title)
	{
		Inline item = link(std::move(label), std::move(destination), std::move(title));
		item.kind = InlineKind::Image;
		return item;
	}

	cppString Inline::plain() const
	{
		return text;
	}

	cppString Inline::html() const
	{
		switch (kind)
		{
		case InlineKind::Text:
			return escape_html(text);
		case InlineKind::Emphasis:
			return cppString("<em>") + escape_html(text) + "</em>";
		case InlineKind::Strong:
			return cppString("<strong>") + escape_html(text) + "</strong>";
		case InlineKind::CodeSpan:
			return cppString("<code>") + escape_html(text) + "</code>";
		case InlineKind::Link:
		{
			cppString out = "<a href=\"" + escape_html(target, true) + String(1, '"');
			if (!title.empty())
				out += cppString(" title=\"") + escape_html(title, true) + String(1, '"');
			return out + String(1, '>') + escape_html(text) + "</a>";
		}
		case InlineKind::Image:
		{
			cppString out = "<img src=\"" + escape_html(target, true) +
				cppString("\" alt=\"") + escape_html(text, true) + String(1, '"');
			if (!title.empty())
				out += cppString(" title=\"") + escape_html(title, true) + String(1, '"');
			return out + " />";
		}
		case InlineKind::LineBreak:
			return cppString("<br />");
		}
		return cppString();
	}

	cppString Inline::markdown() const
	{
		switch (kind)
		{
		case InlineKind::Text:
			return text;
		case InlineKind::Emphasis:
			return cppString("*") + text + String(1, '*');
		case InlineKind::Strong:
			return cppString("**") + text + "**";
		case InlineKind::CodeSpan:
			return cppString("`") + text + String(1, '`');
		case InlineKind::Link:
		case InlineKind::Image:
		{
			cppString out = kind == InlineKind::Image ? "![" : "[";
			out += text + "](" + target;
			if (!title.empty()) out += cppString(" \"") + title + String(1, '"');
			return out + String(1, ')');
		}
		case InlineKind::LineBreak:
			return cppString("\n");
		}
		return cppString();
	}

	cppString Block::plain() const
	{
		Bytes out;
		if (kind == BlockKind::CodeBlock)
			out = static_cast<String>(code);
		else if (kind == BlockKind::List)
		{
			for (const auto& item : items)
			{
				for (const Inline& part : item) out += static_cast<String>(part.plain());
				out.push_back('\n');
			}
		}
		else if (kind == BlockKind::Table)
		{
			for (const auto& row : rows)
			{
				for (std::size_t i = 0; i < row.size(); ++i)
				{
					if (i) out.push_back('\t');
					out += static_cast<String>(row[i].plain());
				}
				out.push_back('\n');
			}
		}
		else
			for (const Inline& part : inlines) out += static_cast<String>(part.plain());
		return cppString(out);
	}

	cppString Block::html() const
	{
		const auto inline_html = [](const std::vector<Inline>& parts)
		{
			Bytes out;
			for (const Inline& part : parts) out += static_cast<String>(part.html());
			return cppString(out);
		};

		switch (kind)
		{
		case BlockKind::Heading:
		{
			const Bytes number = std::to_string(level);
			const Bytes tag = "<h" + number + '>';
			return cppString(tag + static_cast<String>(inline_html(inlines)) +
				"</h" + number + '>');
		}
		case BlockKind::Paragraph:
			return cppString("<p>") + inline_html(inlines) + "</p>";
		case BlockKind::Quote:
			return cppString("<blockquote><p>") + inline_html(inlines) +
				"</p></blockquote>";
		case BlockKind::CodeBlock:
		{
			cppString opening = "<pre><code";
			const Bytes info_text = trim(static_cast<String>(info));
			if (!info_text.empty())
			{
				const std::size_t space = info_text.find_first_of(" \t");
				const Bytes language = info_text.substr(0, space);
				opening += cppString(" class=\"language-") +
					escape_html(cppString(language), true) + String(1, '"');
			}
			return opening + String(1, '>') + escape_html(code) + "</code></pre>";
		}
		case BlockKind::List:
		{
			cppString out = ordered ? "<ol>" : "<ul>";
			for (const auto& item : items)
				out += cppString("<li>") + inline_html(item) + "</li>";
			return out + (ordered ? "</ol>" : "</ul>");
		}
		case BlockKind::Table:
		{
			cppString out = "<table>";
			if (has_header && !rows.empty())
			{
				out += "<thead><tr>";
				for (const Inline& cell : rows.front())
					out += cppString("<th>") + cell.html() + "</th>";
				out += "</tr></thead>";
			}
			out += "<tbody>";
			const std::size_t first = has_header && !rows.empty() ? 1 : 0;
			for (std::size_t i = first; i < rows.size(); ++i)
			{
				out += "<tr>";
				for (const Inline& cell : rows[i])
					out += cppString("<td>") + cell.html() + "</td>";
				out += "</tr>";
			}
			return out + "</tbody></table>";
		}
		case BlockKind::Rule:
			return cppString("<hr />");
		}
		return cppString();
	}

	cppString Block::markdown() const
	{
		const auto inline_markdown = [](const std::vector<Inline>& parts)
		{
			Bytes out;
			for (const Inline& part : parts) out += static_cast<String>(part.markdown());
			return cppString(out);
		};

		switch (kind)
		{
		case BlockKind::Heading:
			return cppString(Bytes(level, '#')) + String(1, ' ') +
				inline_markdown(inlines);
		case BlockKind::Paragraph:
			return inline_markdown(inlines);
		case BlockKind::Quote:
		{
			const String body = static_cast<String>(inline_markdown(inlines));
			Bytes out;
			std::size_t start = 0;
			do
			{
				const std::size_t end = body.find('\n', start);
				out += "> " + body.substr(start,
					end == Bytes::npos ? Bytes::npos : end - start);
				if (end == Bytes::npos) break;
				out.push_back('\n');
				start = end + 1;
			} while (start < body.size());
			return cppString(out);
		}
		case BlockKind::CodeBlock:
			return cppString("```") + info + String(1, '\n') + code + "\n```";
		case BlockKind::List:
		{
			Bytes out;
			for (std::size_t i = 0; i < items.size(); ++i)
			{
				if (i) out.push_back('\n');
				out += static_cast<String>(ordered ?
					cppString(static_cast<int>(i + 1)) + ". " : cppString("- "));
				out += static_cast<String>(inline_markdown(items[i]));
			}
			return cppString(out);
		}
		case BlockKind::Table:
		{
			if (rows.empty()) return cppString();
			const std::size_t columns = rows.front().size();
			Bytes out = "|";
			for (const Inline& cell : rows.front())
				out += ' ' + static_cast<String>(cell.markdown()) + " |";
			out += "\n|";
			for (std::size_t i = 0; i < columns; ++i) out += " --- |";
			const std::size_t first = has_header ? 1 : 0;
			for (std::size_t i = first; i < rows.size(); ++i)
			{
				out += "\n|";
				for (std::size_t column = 0; column < columns; ++column)
				{
					out.push_back(' ');
					if (column < rows[i].size())
						out += static_cast<String>(rows[i][column].markdown());
					out += " |";
				}
			}
			return cppString(out);
		}
		case BlockKind::Rule:
			return cppString("---");
		}
		return cppString();
	}

	void Document::append(Block block)
	{
		m_blocks.push_back(std::move(block));
	}

	void Document::clear() noexcept
	{
		m_blocks.clear();
	}

	const Block& Document::block(std::size_t index) const
	{
		if (index >= m_blocks.size())
			throw Index_Out_Of_Range("markdown: block index out of range");
		return m_blocks[index];
	}

	cppString Document::to_text() const
	{
		Bytes out;
		for (const Block& item : m_blocks)
		{
			if (!out.empty()) out += "\n\n";
			out += static_cast<String>(item.plain());
		}
		return cppString(out);
	}

	cppString Document::to_html() const
	{
		Bytes out;
		for (const Block& item : m_blocks)
		{
			if (!out.empty()) out.push_back('\n');
			out += static_cast<String>(item.html());
		}
		return cppString(out);
	}

	cppString Document::to_markdown() const
	{
		Bytes out;
		for (const Block& item : m_blocks)
		{
			if (!out.empty()) out += "\n\n";
			out += static_cast<String>(item.markdown());
		}
		return cppString(out);
	}

	Document Document::parse(const cppString& text)
	{
		const std::vector<cppString> source_lines = split_lines(text);
		std::vector<Bytes> lines;
		lines.reserve(source_lines.size());
		for (const cppString& line : source_lines)
			lines.push_back(static_cast<String>(line));

		Document document;
		std::size_t index = 0;
		while (index < lines.size())
		{
			const Bytes line = lines[index];
			if (trim(line).empty())
			{
				++index;
				continue;
			}

			// ATX heading: 1-6 leading '#' followed by a space.
			std::size_t hashes = 0;
			while (hashes < line.size() && line[hashes] == '#') ++hashes;
			if (hashes >= 1 && hashes <= 6 && hashes < line.size() &&
				is_space(static_cast<unsigned char>(line[hashes])))
			{
				Block block;
				block.kind = BlockKind::Heading;
				block.level = static_cast<unsigned>(hashes);
				block.inlines = parse_inlines(trim(line.substr(hashes + 1)));
				document.append(std::move(block));
				++index;
				continue;
			}

			// Fenced code block.
			const char fence = line[0];
			if ((fence == '`' || fence == '~') && line.size() >= 3 &&
				line[1] == fence && line[2] == fence)
			{
				Block block;
				block.kind = BlockKind::CodeBlock;
				block.info = cppString(trim(line.substr(3)));
				const Bytes marker(3, fence);
				++index;
				Bytes body;
				bool closed = false;
				while (index < lines.size())
				{
					if (trim(lines[index]).compare(0, 3, marker) == 0)
					{
						closed = true;
						++index;
						break;
					}
					if (!body.empty()) body.push_back('\n');
					body += lines[index++];
				}
				require(closed, "markdown: unclosed fenced code block");
				block.code = cppString(body);
				document.append(std::move(block));
				continue;
			}

			if (is_rule(line))
			{
				Block block;
				block.kind = BlockKind::Rule;
				document.append(std::move(block));
				++index;
				continue;
			}

			// GFM table: a pipe row followed by a delimiter row.
			if (line.find('|') != Bytes::npos && index + 1 < lines.size() &&
				is_table_separator(lines[index + 1]))
			{
				Block block;
				block.kind = BlockKind::Table;
				block.has_header = true;
				const auto append_row = [&block](const Bytes& source)
				{
					std::vector<Inline> cells;
					for (const Bytes& cell : split_cells(source))
						cells.push_back(Inline::literal(cppString(cell)));
					block.rows.push_back(std::move(cells));
				};

				append_row(lines[index]);       // header
				index += 2;                     // skip the separator row
				while (index < lines.size() &&
					!trim(lines[index]).empty() &&
					lines[index].find('|') != Bytes::npos)
				{
					if (!is_table_separator(lines[index]))
						append_row(lines[index]);
					++index;
				}
				document.append(std::move(block));
				continue;
			}

			// Block quote.
			if (!trim(line).empty() && trim(line)[0] == '>')
			{
				Bytes body;
				while (index < lines.size() && !trim(lines[index]).empty() &&
					trim(lines[index])[0] == '>')
				{
					Bytes quoted = trim(lines[index]);
					quoted.erase(quoted.begin());
					if (!quoted.empty() && quoted[0] == ' ') quoted.erase(quoted.begin());
					if (!body.empty()) body.push_back('\n');
					body += quoted;
					++index;
				}
				Block block;
				block.kind = BlockKind::Quote;
				block.inlines = parse_inlines(body);
				document.append(std::move(block));
				continue;
			}

			// Lists: -, *, + or 1. markers, all items of one list in a row.
			const Bytes first = trim(line);
			bool bullet = false;
			bool ordered = false;
			if (first.size() >= 2 &&
				(first[0] == '-' || first[0] == '*' || first[0] == '+') &&
				is_space(static_cast<unsigned char>(first[1])))
				bullet = true;
			if (first.size() >= 2 && std::isdigit(static_cast<unsigned char>(first[0])) &&
				first[1] == '.')
				ordered = true;
			if (bullet || ordered)
			{
				Block block;
				block.kind = BlockKind::List;
				block.ordered = ordered;
				while (index < lines.size())
				{
					const Bytes item = trim(lines[index]);
					if (item.empty()) break;
					const bool item_bullet = item.size() >= 2 &&
						(item[0] == '-' || item[0] == '*' || item[0] == '+') &&
						is_space(static_cast<unsigned char>(item[1]));
					const bool item_ordered = item.size() >= 2 &&
						std::isdigit(static_cast<unsigned char>(item[0])) && item[1] == '.';
					if ((ordered && !item_ordered) || (!ordered && !item_bullet)) break;
					std::size_t skip = 2;
					if (ordered)
					{
						while (skip < item.size() && item[skip - 1] != '.') ++skip;
						while (skip < item.size() &&
							is_space(static_cast<unsigned char>(item[skip]))) ++skip;
					}
					block.items.push_back(parse_inlines(item.substr(skip)));
					++index;
				}
				document.append(std::move(block));
				continue;
			}

			// Paragraph: collect lines until a blank line or another block.
			Bytes body;
			while (index < lines.size() && !trim(lines[index]).empty() &&
				!starts_block(lines[index]))
			{
				if (!body.empty()) body.push_back('\n');
				body += lines[index++];
			}
			if (body.empty()) body = lines[index++];
			Block block;
			block.kind = BlockKind::Paragraph;
			block.inlines = parse_inlines(body);
			document.append(std::move(block));
		}
		return document;
	}

	Document Document::from_wpsword(const cppstr::wpsword::Document& source)
	{
		namespace wps = cppstr::wpsword;
		Document document;
		for (std::size_t i = 0; i < source.block_count(); ++i)
		{
			const wps::Block& item = source.block(i);
			if (item.kind == wps::Block::Kind::Table)
			{
				Block block;
				block.kind = BlockKind::Table;
				block.has_header = item.table.row_count() > 1;
				for (const auto& row : item.table.rows)
				{
					std::vector<Inline> cells;
					for (const cppString& cell : row)
						cells.push_back(Inline::literal(cell));
					block.rows.push_back(std::move(cells));
				}
				document.append(std::move(block));
				continue;
			}

			Block block;
			const wps::Paragraph& paragraph = item.paragraph;
			switch (paragraph.kind)
			{
			case wps::ParagraphKind::Heading1: case wps::ParagraphKind::Heading2:
			case wps::ParagraphKind::Heading3: case wps::ParagraphKind::Heading4:
			case wps::ParagraphKind::Heading5: case wps::ParagraphKind::Heading6:
				block.kind = BlockKind::Heading;
				block.level = static_cast<unsigned>(paragraph.kind) -
					static_cast<unsigned>(wps::ParagraphKind::Heading1) + 1;
				break;
			case wps::ParagraphKind::Quote:
				block.kind = BlockKind::Quote;
				break;
			case wps::ParagraphKind::ListBullet:
			case wps::ParagraphKind::ListNumber:
				block.kind = BlockKind::List;
				block.ordered = paragraph.kind == wps::ParagraphKind::ListNumber;
				break;
			case wps::ParagraphKind::Code:
				block.kind = BlockKind::CodeBlock;
				break;
			default:
				block.kind = BlockKind::Paragraph;
				break;
			}

			for (const wps::Run& run : paragraph.runs)
			{
				if (run.bold) block.inlines.push_back(Inline::strong(run.text));
				else if (run.italic) block.inlines.push_back(Inline::emphasis(run.text));
				else block.inlines.push_back(Inline::literal(run.text));
			}

			if (block.kind == BlockKind::CodeBlock)
				block.code = paragraph.text();
			else if (block.kind == BlockKind::List)
			{
				block.items.push_back(block.inlines);
				block.inlines.clear();
			}
			document.append(std::move(block));
		}
		return document;
	}
}
