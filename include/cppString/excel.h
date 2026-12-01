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

#ifndef CPPSTRING_EXCEL_H_
#define CPPSTRING_EXCEL_H_

#include "cppString.h"

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

// excel - Excel .xlsx workbook support without third-party dependencies.
//
// Scope (OOXML "SpreadsheetML" core subset):
//   * Read .xlsx packages: ZIP (stored + deflate) with central directory,
//     shared strings (including rich-text runs), inline strings, numbers,
//     booleans, formula definitions and cached values.
//   * Write .xlsx packages: minimal OOXML parts, inline strings, stored ZIP
//     entries — files open in Excel / LibreOffice and round-trip in this
//     library. ZIP64 and encrypted packages are outside the scope.
//   * Sparse Cell/Sheet/Workbook model with A1 reference helpers, CSV import
//     and export (RFC 4180 through cppstr::csv::parse_rows/write_rows).
//
// All byte containers (Workbook::parse / dump) are binary-safe cppString.
// Corrupt or unsupported packages throw Invalid_Format / Invalid_Conversion.

namespace cppstr::excel
{
	// ---- A1 reference helpers ----

	// 0-based column -> "A", "B", ..., "Z", "AA", ...
	[[nodiscard]] cppString column_name(std::size_t column);

	// "A" -> 0; throws Invalid_Argument on empty / non-letter input.
	[[nodiscard]] std::size_t column_index(const cppString& name);

	// Zero-based (row, column) pair parsed from "A1" / "$B$12".
	// Throws Invalid_Argument on malformed references.
	struct CellRef
	{
		std::size_t row = 0;
		std::size_t column = 0;
	};
	[[nodiscard]] CellRef parse_ref(const cppString& ref);
	[[nodiscard]] cppString format_ref(std::size_t row, std::size_t column);

	// ---- cell model ----

	enum class CellType
	{
		Empty,
		String,
		Number,
		Boolean,
		Formula
	};

	struct Cell
	{
		CellType type = CellType::Empty;
		cppString text{};        // string value (or formula source)
		double number = 0.0;     // numeric value / cached formula result
		bool boolean = false;
		cppString formula{};     // formula source when type == Formula

		static Cell string(const cppString& value);
		static Cell numeric(double value);
		static Cell logical(bool value);
		// A formula cell keeps both its source and its cached result.
		static Cell formula_cell(const cppString& source, double cached);
		// Value of the cell as text (cached number for formulas).
		[[nodiscard]] cppString display() const;
	};

	// ---- sheet ----

	class CPPSTRING_EXPORT Sheet
	{
		// Workbook::dump serializes the ordered cell map directly.
		friend class Workbook;

		cppString m_name{};
		std::map<std::pair<std::size_t, std::size_t>, Cell> m_cells{};

	public:
		explicit Sheet(cppString name = "Sheet1");

		[[nodiscard]] const cppString& name() const noexcept { return m_name; }
		void set_name(cppString name);

		// Missing cells read back as CellType::Empty.
		[[nodiscard]] Cell get(std::size_t row, std::size_t column) const;
		[[nodiscard]] Cell get(const CellRef& ref) const;
		[[nodiscard]] Cell get(const cppString& ref) const;
		void set(std::size_t row, std::size_t column, Cell cell);
		void set(const CellRef& ref, Cell cell);
		void clear(std::size_t row, std::size_t column);
		void clear() noexcept;

		// One past the largest populated row / column; zero for an empty sheet.
		[[nodiscard]] std::size_t row_count() const noexcept;
		[[nodiscard]] std::size_t column_count() const noexcept;

		// Export the populated rectangle as RFC 4180 CSV (values only;
		// formula cells export their cached result). Empty cells are blank.
		[[nodiscard]] cppString to_csv(char delimiter = ',') const;

		// Replace the sheet contents from CSV text. delimiter '\0' auto-detects.
		static Sheet from_csv(const cppString& name, const cppString& text,
			char delimiter = '\0');
	};

	// ---- workbook ----

	class CPPSTRING_EXPORT Workbook
	{
		std::vector<Sheet> m_sheets{};

	public:
		Workbook() = default;

		// Throws Invalid_Argument when the name is empty or duplicated;
		// returns the index of the new sheet.
		std::size_t add_sheet(const cppString& name);
		std::size_t sheet_count() const noexcept { return m_sheets.size(); }

		// Throws Index_Out_Of_Range / Invalid_Argument respectively.
		[[nodiscard]] Sheet& sheet(std::size_t index);
		[[nodiscard]] const Sheet& sheet(std::size_t index) const;
		[[nodiscard]] Sheet& sheet(const cppString& name);
		[[nodiscard]] const Sheet& sheet(const cppString& name) const;
		[[nodiscard]] std::size_t sheet_index(const cppString& name) const noexcept;

		// Binary-safe in-memory xlsx parsing / serialization.
		[[nodiscard]] static Workbook parse(const cppString& bytes);
		[[nodiscard]] cppString dump() const;

		// File convenience wrappers. Throws Invalid_Operation when the file
		// cannot be read or written.
		[[nodiscard]] static Workbook load(const String& path);
		void save(const String& path) const;
	};
}

#endif
