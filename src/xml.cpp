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

#include "xml.h"

#include <array>
#include <cctype>
#include <cstring>
#include <utility>

namespace cppstr::xml {

namespace
{
	constexpr std::size_t kMaxDepth = 512;

	void require(bool condition, const char* message)
	{
		if (!condition)
			throw Invalid_Format(message);
	}

	bool starts_with(const cppString& data, std::size_t at, const char* prefix)
	{
		const std::size_t n = std::strlen(prefix);
		return at + n <= data.size() && data.substr(at, n) == prefix;
	}

	void skip_ws(const cppString& data, std::size_t& at)
	{
		while (at < data.size() && std::isspace(static_cast<unsigned char>(data[at])))
			++at;
	}

	// Skips <!-- comment --> / <![CDATA[ ... ]]> / <!DOCTYPE ...>.
	// The caller has consumed "<!". Returns false when this is not a
	// recognised bang construct (i.e. a regular tag follows).
	bool skip_bang(const cppString& data, std::size_t& at)
	{
		if (starts_with(data, at, "--"))
		{
			const std::size_t end = data.find("-->", at + 2);
			require(end != cppString::npos, "xml: unterminated comment");
			at = end + 3;
			return true;
		}
		if (starts_with(data, at, "[CDATA["))
		{
			const std::size_t end = data.find("]]>", at + 7);
			require(end != cppString::npos, "xml: unterminated CDATA section");
			at = end + 3;
			return true;
		}
		if (starts_with(data, at, "DOCTYPE"))
		{
			// Skip up to the matching '>'; an internal subset [ ... ] may
			// itself contain '>'.
			std::size_t depth = 0;
			for (std::size_t i = at + 7; i < data.size(); ++i)
			{
				if (data[i] == '[')
					++depth;
				else if (data[i] == ']')
				{
					require(depth > 0, "xml: unbalanced DOCTYPE subset");
					--depth;
				}
				else if (data[i] == '>' && depth == 0)
				{
					at = i + 1;
					return true;
				}
			}
			throw Invalid_Format("xml: unterminated DOCTYPE");
		}
		return false;
	}

	// Skips <? ... ?> (declaration / processing instruction). When
	// capture is non-null the body between the delimiters is stored.
	void skip_pi(const cppString& data, std::size_t& at, cppString* capture = nullptr)
	{
		const std::size_t end = data.find("?>", at);
		require(end != cppString::npos, "xml: unterminated processing instruction");
		if (capture != nullptr)
			*capture = data.substr(at, end - at);
		at = end + 2;
	}

	// Reads a quoted attribute value starting at the quote character.
	cppString read_quoted(const cppString& data, std::size_t& at)
	{
		require(at < data.size(), "xml: attribute value expected");
		const char quote = data[at];
		require(quote == '"' || quote == '\'', "xml: bad attribute quote");
		++at;
		cppString out;
		while (at < data.size() && data[at] != quote)
			out.push_back(data[at++]);
		require(at < data.size(), "xml: unterminated attribute value");
		++at; // closing quote
		return unescape(out);
	}

	bool is_name_start(char ch)
	{
		return std::isalpha(static_cast<unsigned char>(ch)) || ch == '_' || ch == ':';
	}

	bool is_name_char(char ch)
	{
		return is_name_start(ch) || std::isdigit(static_cast<unsigned char>(ch))
			|| ch == '-' || ch == '.';
	}

	cppString read_name(const cppString& data, std::size_t& at)
	{
		require(at < data.size() && is_name_start(data[at]),
			"xml: element or attribute name expected");
		const std::size_t begin = at;
		while (at < data.size() && is_name_char(data[at]))
			++at;
		return data.substr(begin, at - begin);
	}

	Element parse_element(const cppString& data, std::size_t& at, int depth);
}

// ---- escape / unescape --------------------------------------------------

cppString escape(const cppString& text)
{
	cppString out;
	out.reserve(text.size() + text.size() / 4);
	for (const char ch : text)
	{
		switch (ch)
		{
		case '&': out += "&amp;"; break;
		case '<': out += "&lt;"; break;
		case '>': out += "&gt;"; break;
		case '"': out += "&quot;"; break;
		case '\'': out += "&apos;"; break;
		default: out.push_back(ch); break;
		}
	}
	return out;
}

cppString unescape(const cppString& text)
{
	cppString out;
	out.reserve(text.size());
	for (std::size_t i = 0; i < text.size(); ++i)
	{
		if (text[i] != '&')
		{
			out.push_back(text[i]);
			continue;
		}

		const std::size_t semi = text.find(';', i);
		// Longer references are legal when zero-padded; the bound only
		// keeps hostile input from scanning arbitrarily far. Overflow
		// is rejected by the digit loops below.
		if (semi == cppString::npos || semi - i > 32)
		{
			out.push_back(text[i]);
			continue;
		}

		const cppString entity = text.substr(i + 1, semi - i - 1);
		if (entity == "amp") { out.push_back('&'); i = semi; continue; }
		else if (entity == "lt") { out.push_back('<'); i = semi; continue; }
		else if (entity == "gt") { out.push_back('>'); i = semi; continue; }
		else if (entity == "quot") { out.push_back('"'); i = semi; continue; }
		else if (entity == "apos") { out.push_back('\''); i = semi; continue; }
		else if (entity.size() > 1 && entity[0] == '#')
		{
			unsigned long code = 0;
			bool ok = true;
			if (entity[1] == 'x' || entity[1] == 'X')
			{
				if (entity.size() < 3) ok = false;
				for (std::size_t k = 2; ok && k < entity.size(); ++k)
				{
					const char ch = entity[k];
					unsigned long digit = 0;
					if (ch >= '0' && ch <= '9') digit = static_cast<unsigned long>(ch - '0');
					else if (ch >= 'a' && ch <= 'f') digit = static_cast<unsigned long>(ch - 'a' + 10);
					else if (ch >= 'A' && ch <= 'F') digit = static_cast<unsigned long>(ch - 'A' + 10);
					else { ok = false; continue; }
					if (code > (0x10FFFFUL - digit) / 16) { ok = false; continue; }
					code = code * 16 + digit;
				}
			}
			else
			{
				for (std::size_t k = 1; ok && k < entity.size(); ++k)
				{
					const char ch = entity[k];
					if (ch < '0' || ch > '9') { ok = false; break; }
					const unsigned long digit = static_cast<unsigned long>(ch - '0');
					if (code > (0x10FFFFUL - digit) / 10) { ok = false; break; }
					code = code * 10 + digit;
				}
			}
			// XML 1.0 Char excludes NUL, surrogates, U+FFFE/U+FFFF and
			// anything above U+10FFFF. Keep such references verbatim
			// instead of emitting invalid UTF-8.
			if (ok && (code == 0 || code > 0x10FFFF ||
				(code >= 0xD800 && code <= 0xDFFF) ||
				code == 0xFFFE || code == 0xFFFF))
				ok = false;
			if (ok)
			{
				// Encode as UTF-8.
				if (code < 0x80)
					out.push_back(static_cast<char>(code));
				else if (code < 0x800)
				{
					out.push_back(static_cast<char>(0xC0 | (code >> 6)));
					out.push_back(static_cast<char>(0x80 | (code & 0x3F)));
				}
				else if (code < 0x10000)
				{
					out.push_back(static_cast<char>(0xE0 | (code >> 12)));
					out.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3F)));
					out.push_back(static_cast<char>(0x80 | (code & 0x3F)));
				}
				else
				{
					out.push_back(static_cast<char>(0xF0 | (code >> 18)));
					out.push_back(static_cast<char>(0x80 | ((code >> 12) & 0x3F)));
					out.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3F)));
					out.push_back(static_cast<char>(0x80 | (code & 0x3F)));
				}
				i = semi;
				continue;
			}
			// Not a valid reference: emit verbatim.
			out.push_back('&');
		}
		else
			out.push_back('&');
	}
	return out;
}

// ---- Element ------------------------------------------------------------

Element::Element(cppString name) : m_name(std::move(name)) {}

const cppString* Element::attribute(const cppString& name) const
{
	for (const auto& attr : m_attributes)
	{
		if (attr.first == name)
			return &attr.second;
	}
	return nullptr;
}

bool Element::has_attribute(const cppString& name) const
{
	return attribute(name) != nullptr;
}

void Element::set_attribute(cppString name, cppString value)
{
	for (auto& attr : m_attributes)
	{
		if (attr.first == name)
		{
			attr.second = std::move(value);
			return;
		}
	}
	m_attributes.emplace_back(std::move(name), std::move(value));
}

void Element::remove_attribute(const cppString& name)
{
	for (std::size_t i = 0; i < m_attributes.size(); ++i)
	{
		if (m_attributes[i].first == name)
		{
			m_attributes.erase(m_attributes.begin() +
				static_cast<std::ptrdiff_t>(i));
			return;
		}
	}
}

const cppString& Element::attribute_name(std::size_t index) const
{
	return m_attributes.at(index).first;
}

const cppString& Element::attribute_value(std::size_t index) const
{
	return m_attributes.at(index).second;
}

Element& Element::add_child(Element element)
{
	m_children.push_back(std::move(element));
	return m_children.back();
}

Element& Element::add_child(cppString name)
{
	m_children.emplace_back(std::move(name));
	return m_children.back();
}

const Element* Element::find(const cppString& name) const
{
	for (const Element& child : m_children)
	{
		if (child.name() == name)
			return &child;
	}
	return nullptr;
}

const Element* Element::find(std::initializer_list<const char*> path) const
{
	const Element* current = this;
	for (const char* step : path)
	{
		current = current->find(cppString(step));
		if (current == nullptr)
			return nullptr;
	}
	return current;
}

const Element* Element::find_descendant(const cppString& name) const
{
	for (const Element& child : m_children)
	{
		if (child.name() == name)
			return &child;
		const Element* nested = child.find_descendant(name);
		if (nested != nullptr)
			return nested;
	}
	return nullptr;
}

cppString Element::flattened_text() const
{
	cppString out;
	flattened_text_impl(out);
	return out;
}

void Element::flattened_text_impl(cppString& out) const
{
	if (!m_text.empty())
	{
		if (!out.empty() &&
			!std::isspace(static_cast<unsigned char>(out.back())) &&
			!std::isspace(static_cast<unsigned char>(m_text.front())))
			out.push_back(' ');
		out += m_text;
	}
	for (const Element& child : m_children)
		child.flattened_text_impl(out);
}

cppString Element::to_xml(bool pretty) const
{
	cppString out;
	to_xml_impl(out, 0, pretty);
	return out;
}

void Element::to_xml_impl(cppString& out, int depth, bool pretty) const
{
	const auto indent = [&]()
	{
		if (pretty)
		{
			out.push_back('\n');
			for (int i = 0; i < depth; ++i) out += "  ";
		}
	};

	indent();
	out.push_back('<');
	out += m_name;
	for (const auto& attr : m_attributes)
	{
		out.push_back(' ');
		out += attr.first;
		out += "=\"";
		out += escape(attr.second);
		out.push_back('"');
	}

	if (m_children.empty() && m_text.empty())
	{
		out += "/>";
		return;
	}

	out.push_back('>');

	// Pure text element stays on one line; mixed content nests.
	const bool text_only = m_children.empty();
	if (!text_only && pretty && !m_text.empty())
	{
		out += "\n";  // text and children each get their own line
		for (int i = 0; i < depth + 1; ++i) out += "  ";
	}
	out += escape(m_text);

	for (const Element& child : m_children)
		child.to_xml_impl(out, depth + 1, pretty);

	if (!text_only)
		indent();
	out += "</";
	out += m_name;
	out.push_back('>');
}

// ---- parsing ------------------------------------------------------------

namespace
{
	// Parses the element with `name` already consumed; `at` points right
	// after the name (before whitespace / attributes / '>' / '/>').
	Element parse_element_impl(const cppString& data, std::size_t& at,
		cppString name, int depth)
	{
		require(depth <= static_cast<int>(kMaxDepth),
			"xml: element nesting too deep");

		Element element(std::move(name));

		// Attribute list / tag end.
		for (;;)
		{
			skip_ws(data, at);
			require(at < data.size(), "xml: unterminated start tag");
			if (data[at] == '>')
			{
				++at;
				break;
			}
			if (data[at] == '/' )
			{
				require(at + 1 < data.size() && data[at + 1] == '>',
					"xml: malformed self-closing tag");
				at += 2;
				return element; // self-closing
			}

			const cppString attr_name = read_name(data, at);
			skip_ws(data, at);
			require(at < data.size() && data[at] == '=',
				"xml: '=' expected after attribute name");
			++at;
			skip_ws(data, at);
			element.set_attribute(attr_name, read_quoted(data, at));
		}

		// Body: text, character references, child elements, CDATA.
		for (;;)
		{
			if (at >= data.size())
				throw Invalid_Format("xml: unexpected end of document");

			if (starts_with(data, at, "</"))
			{
				// Closing tag: verify it matches.
				at += 2;
				const cppString close = read_name(data, at);
				require(close == element.name(),
					"xml: mismatched closing tag");
				skip_ws(data, at);
				require(at < data.size() && data[at] == '>',
					"xml: malformed closing tag");
				++at;
				return element;
			}

			if (data[at] == '<')
			{
				if (starts_with(data, at, "<!--"))
				{
					at += 2;
					(void)skip_bang(data, at); // comment
					continue;
				}
				if (starts_with(data, at, "<![CDATA["))
				{
					at += 9;
					const std::size_t end = data.find("]]>", at);
					require(end != cppString::npos,
						"xml: unterminated CDATA section");
					element.append_text(data.substr(at, end - at));
					at = end + 3;
					continue;
				}
				if (starts_with(data, at, "<!"))
				{
					at += 2;
					(void)skip_bang(data, at);
					continue;
				}
				if (at + 1 < data.size() && data[at + 1] == '?')
				{
					at += 2;
					skip_pi(data, at);
					continue;
				}

				// Child element.
				++at; // '<'
				const cppString child_name = read_name(data, at);
				Element child = parse_element_impl(data, at,
					std::move(child_name), depth + 1);
				element.add_child(std::move(child));
				continue;
			}

			// Character data until the next '<'.
			const std::size_t begin = at;
			while (at < data.size() && data[at] != '<')
				++at;
			require(at > begin, "xml: empty character data");
			element.append_text(unescape(data.substr(begin, at - begin)));
		}
	}
}

Document Document::parse(const cppString& bytes)
{
	std::size_t at = 0;
	Document document;

	// Prolog: whitespace, XML declaration, comments, PIs, DOCTYPE.
	for (;;)
	{
		skip_ws(bytes, at);
		if (at >= bytes.size())
			break;
		if (starts_with(bytes, at, "<?"))
		{
			at += 2;
			cppString body;
			skip_pi(bytes, at, &body);
			// Detect the XML declaration (not a PI).
			if (body.size() >= 3 &&
				body.substr(0, 3) == "xml" &&
				(body.size() == 3 || std::isspace(
					static_cast<unsigned char>(body[3]))))
			{
				// encoding="..." pseudo-attribute.
				const std::size_t enc = body.find("encoding");
				if (enc != cppString::npos)
				{
					std::size_t q = body.find('=', enc);
					require(q != cppString::npos,
						"xml: malformed XML declaration");
					++q;
					while (q < body.size() && std::isspace(
						static_cast<unsigned char>(body[q])))
						++q;
					require(q < body.size() &&
						(body[q] == '"' || body[q] == '\''),
						"xml: malformed encoding pseudo-attribute");
					document.m_encoding = read_quoted(body, q);
				}
			}
			continue;
		}
		if (starts_with(bytes, at, "<!--"))
		{
			at += 2;
			(void)skip_bang(bytes, at);
			continue;
		}
		if (starts_with(bytes, at, "<!"))
		{
			at += 2;
			(void)skip_bang(bytes, at);
			continue;
		}
		break;
	}

	// Root element.
	require(at < bytes.size() && bytes[at] == '<' &&
		at + 1 < bytes.size() && bytes[at + 1] != '?' &&
		bytes[at + 1] != '!' && bytes[at + 1] != '/',
		"xml: root element expected");
	++at; // '<'
	const cppString root_name = read_name(bytes, at);
	document.m_root = parse_element_impl(bytes, at,
		std::move(root_name), 1);

	// Trailing content may only be whitespace and comments.
	for (;;)
	{
		skip_ws(bytes, at);
		if (at >= bytes.size())
			break;
		if (starts_with(bytes, at, "<!--"))
		{
			at += 2;
			(void)skip_bang(bytes, at);
			continue;
		}
		throw Invalid_Format("xml: trailing content after root element");
	}

	return document;
}

Document Document::create(cppString root_name)
{
	Document document;
	document.m_root = Element(std::move(root_name));
	return document;
}

const Element& Document::root() const { return m_root; }
Element& Document::root() { return m_root; }

cppString Document::to_xml(bool pretty) const
{
	cppString out = R"(<?xml version="1.0" encoding="UTF-8" standalone="yes"?>)";
	if (!m_encoding.empty())
		out = "<?xml version=\"1.0\" encoding=\"" +
			m_encoding + "\" standalone=\"yes\"?>";
	out += m_root.to_xml(pretty);
	if (pretty)
		out.push_back('\n');
	return out;
}

} // namespace cppstr::xml
