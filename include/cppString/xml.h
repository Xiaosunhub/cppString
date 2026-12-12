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

#ifndef CPPSTRING_XML_H_
#define CPPSTRING_XML_H_

#include "cppString.h"

#include <cstddef>
#include <initializer_list>
#include <vector>

namespace cppstr::xml {

// =====================================================================
//  xml — zero-dependency XML reader and writer.
//
//  A lightweight DOM: documents parse into an ordered tree of Elements
//  (name, ordered attributes, element children, concatenated text).
//  Supported on input: XML declarations, comments, processing
//  instructions, CDATA sections, DOCTYPE (skipped), self-closing tags,
//  single/double quoted attributes and the five predefined entities plus
//  numeric character references. Namespace prefixes are kept verbatim as
//  part of the element/attribute name ("w:document").
//
//  Errors throw cppstr::Invalid_Format with an "xml: " prefix. Nesting
//  is depth-limited so hostile input cannot exhaust the stack.
// =====================================================================

// Escapes the five XML-special characters (&, <, >, ", ').
[[nodiscard]] cppString escape(const cppString& text);

// Resolves the five predefined entities and numeric character
// references (&#123; / &#x1F600;). Unknown entities are left verbatim.
[[nodiscard]] cppString unescape(const cppString& text);

class Element
{
public:
    Element() = default;
    explicit Element(cppString name);

    // ---- structure ----
    [[nodiscard]] const cppString& name() const noexcept { return m_name; }
    void set_name(cppString name) { m_name = std::move(name); }

    [[nodiscard]] bool empty() const noexcept
    { return m_children.empty() && m_text.empty(); }

    // ---- attributes (insertion-ordered) ----
    [[nodiscard]] std::size_t attribute_count() const noexcept
    { return m_attributes.size(); }

    // Returns nullptr when the attribute is absent.
    [[nodiscard]] const cppString* attribute(const cppString& name) const;
    [[nodiscard]] bool has_attribute(const cppString& name) const;
    void set_attribute(cppString name, cppString value);
    void remove_attribute(const cppString& name);

    // Attribute name/value by position (for ordered inspection).
    [[nodiscard]] const cppString& attribute_name(std::size_t index) const;
    [[nodiscard]] const cppString& attribute_value(std::size_t index) const;

    // ---- children ----
    [[nodiscard]] std::size_t child_count() const noexcept
    { return m_children.size(); }
    [[nodiscard]] const std::vector<Element>& children() const noexcept
    { return m_children; }
    [[nodiscard]] const Element& child(std::size_t index) const
    { return m_children.at(index); }
    [[nodiscard]] Element& child(std::size_t index) { return m_children.at(index); }
    Element& add_child(Element element);
    Element& add_child(cppString name);

    // First direct child element with the given name, or nullptr.
    [[nodiscard]] const Element* find(const cppString& name) const;

    // First direct child element with each of the given names, walked in
    // order (a mini path query: root.find({"body", "p"})).
    [[nodiscard]] const Element* find(
        std::initializer_list<const char*> path) const;

    // Depth-first search for the first element with the given name.
    [[nodiscard]] const Element* find_descendant(const cppString& name) const;

    // ---- text ----
    // Direct text content (character data + CDATA), concatenated.
    [[nodiscard]] const cppString& text() const noexcept { return m_text; }
    void set_text(cppString text) { m_text = std::move(text); }
    void append_text(const cppString& text) { m_text += text; }

    // All text content of this element and its descendants, concatenated
    // (child boundaries get a single space when both sides are non-empty).
    [[nodiscard]] cppString flattened_text() const;

    // ---- serialization ----
    [[nodiscard]] cppString to_xml(bool pretty = false) const;

private:
    void to_xml_impl(cppString& out, int depth, bool pretty) const;
    void flattened_text_impl(cppString& out) const;

    cppString m_name{};
    std::vector<std::pair<cppString, cppString>> m_attributes{};
    std::vector<Element> m_children{};
    cppString m_text{};
};

class Document
{
public:
    Document() = default;

    // Parses an XML document; the prolog may contain an XML declaration,
    // comments, processing instructions and a DOCTYPE. Exactly one root
    // element is required.
    [[nodiscard]] static Document parse(const cppString& bytes);

    // Creates a document with the given root element name.
    [[nodiscard]] static Document create(cppString root_name);

    [[nodiscard]] const Element& root() const;
    [[nodiscard]] Element& root();

    // Value of the encoding= pseudo-attribute of the XML declaration,
    // or an empty string when absent.
    [[nodiscard]] const cppString& encoding() const noexcept { return m_encoding; }

    [[nodiscard]] cppString to_xml(bool pretty = false) const;

private:
    Element m_root{};
    cppString m_encoding{};
};

} // namespace cppstr::xml

#endif // CPPSTRING_XML_H_
