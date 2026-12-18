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

#include "table.h"
#include "utf8.h"

using CESL::String;
using CESL::table::Align;

namespace
{
	std::size_t width_of(const CESL::String& cell)
	{
		return CESL::utf8::display_width(cell);
	}

	StdString pad_cell(const StdString& text, std::size_t width, Align align)
	{
		const std::size_t w = width_of(CESL::String{ text });

		if (w >= width)
			return text;

		const std::size_t gap = width - w;

		switch (align)
		{
		case Align::Right:
			return StdString(gap, ' ') + text;
		case Align::Center:
		{
			const std::size_t left = gap / 2;
			return StdString(left, ' ') + text + StdString(gap - left, ' ');
		}
		default:
			return text + StdString(gap, ' ');
		}
	}

	StdString border_of(const std::vector<std::size_t>& widths)
	{
		StdString border = "+";

		for (const std::size_t w : widths)
			border += StdString(w + 2, '-') + "+";

		return border;
	}

	void append_row(StdString& out, const std::vector<StdString>& cells,
		const std::vector<std::size_t>& widths, const std::vector<Align>& aligns)
	{
		out += '|';

		for (std::size_t i = 0; i < widths.size(); ++i)
		{
			const StdString cell = i < cells.size() ? cells[i] : StdString{};
			out += ' ';
			out += pad_cell(cell, widths[i], i < aligns.size() ? aligns[i] : Align::Left);
			out += " |";
		}

		out += '\n';
	}
}

String CESL::table::render(const std::vector<std::vector<String>>& rows,
	const std::vector<String>& header,
	const std::vector<Align>& aligns)
{
	// Column count: the widest of header and rows.
	std::size_t cols = header.size();

	for (const auto& row : rows)
		cols = (std::max)(cols, row.size());

	if (cols == 0)
		return String{};

	std::vector<std::size_t> widths(cols, 0);

	auto measure = [&](const std::vector<String>& cells)
	{
		for (std::size_t i = 0; i < cells.size() && i < cols; ++i)
			widths[i] = (std::max)(widths[i], width_of(cells[i]));
	};

	measure(header);

	for (const auto& row : rows)
		measure(row);

	const StdString border = border_of(widths);

	StdString out;
	out.reserve(border.size() * (rows.size() + 3));

	out += border;
	out += '\n';

	if (!header.empty())
	{
		std::vector<StdString> cells;

		for (const auto& h : header)
			cells.push_back(h.s_str());

		append_row(out, cells, widths, aligns);
		out += border;
		out += '\n';
	}

	for (const auto& row : rows)
	{
		std::vector<StdString> cells;

		for (const auto& c : row)
			cells.push_back(c.s_str());

		append_row(out, cells, widths, aligns);
	}

	out += border;

	return String(std::move(out));
}
