// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_

#include "excel.h"
#include "checksum.h"
#include "csv.h"
#include "file.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <locale>
#include <sstream>

namespace cppstr::excel
{
	namespace
	{
		using Bytes = String;

		// ---- little-endian byte helpers (bounds-checked) ----

		void put16(Bytes& out, std::uint16_t value)
		{
			out.push_back(static_cast<char>(value & 0xff));
			out.push_back(static_cast<char>((value >> 8) & 0xff));
		}

		void put32(Bytes& out, std::uint32_t value)
		{
			for (int i = 0; i < 4; ++i)
				out.push_back(static_cast<char>((value >> (8 * i)) & 0xff));
		}

		std::uint16_t get16(const Bytes& data, std::size_t at)
		{
			if (at + 2 > data.size())
				throw Invalid_Format("excel: truncated ZIP structure");

			return static_cast<std::uint16_t>(
				(static_cast<unsigned char>(data[at])) |
				(static_cast<unsigned char>(data[at + 1]) << 8));
		}

		std::uint32_t get32(const Bytes& data, std::size_t at)
		{
			if (at + 4 > data.size())
				throw Invalid_Format("excel: truncated ZIP structure");

			std::uint32_t value = 0;
			for (int i = 0; i < 4; ++i)
				value |= static_cast<std::uint32_t>(
					static_cast<unsigned char>(data[at + i])) << (8 * i);
			return value;
		}

		void require(bool condition, const char* message)
		{
			if (!condition)
				throw Invalid_Format(message);
		}

		// ---- RFC 1951 inflate (stored / fixed / dynamic Huffman) ----

		class BitReader
		{
			const unsigned char* m_data = nullptr;
			std::size_t m_size = 0;
			std::size_t m_pos = 0;
			unsigned m_bits = 0;
			int m_count = 0;

		public:
			BitReader(const Bytes& data)
				: m_data(reinterpret_cast<const unsigned char*>(data.data())),
				  m_size(data.size())
			{
			}

			unsigned read(int count)
			{
				while (m_count < count)
				{
					require(m_pos < m_size, "excel: truncated deflate stream");
					m_bits |= static_cast<unsigned>(m_data[m_pos++]) << m_count;
					m_count += 8;
				}

				const unsigned value = m_bits & ((1u << count) - 1u);
				m_bits >>= count;
				m_count -= count;
				return value;
			}

			// Number of bits consumed so far (including buffered bits).
			std::size_t bit_position() const noexcept
			{
				return m_pos * 8 - static_cast<std::size_t>(m_count);
			}
		};

		class Huffman
		{
			std::array<int, 16> m_counts{};
			std::vector<int> m_symbols{};

		public:
			void build(const unsigned char* lengths, std::size_t count)
			{
				m_counts.fill(0);
				for (std::size_t i = 0; i < count; ++i)
				{
					require(lengths[i] <= 15, "excel: bad Huffman length");
					++m_counts[lengths[i]];
				}

				std::array<int, 16> offsets{};
				int total = 0;
				for (int len = 1; len < 16; ++len)
				{
					offsets[len] = total;
					total += m_counts[len];
				}

				m_symbols.assign(static_cast<std::size_t>(total), 0);
				for (std::size_t symbol = 0; symbol < count; ++symbol)
				{
					const int len = lengths[symbol];
					if (len > 0)
						m_symbols[static_cast<std::size_t>(offsets[len]++)] =
							static_cast<int>(symbol);
				}
			}

			int decode(BitReader& reader) const
			{
				int code = 0;
				int first = 0;
				int index = 0;

				for (int len = 1; len < 16; ++len)
				{
					code |= static_cast<int>(reader.read(1));
					const int count = m_counts[len];

					if (code - first < count)
						return m_symbols[static_cast<std::size_t>(index + code - first)];

					index += count;
					first = (first + count) << 1;
					code <<= 1;
				}

				throw Invalid_Format("excel: invalid Huffman code");
			}
		};

		const std::array<int, 29> LENGTH_BASE{
			3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27,
			31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258 };
		const std::array<int, 29> LENGTH_EXTRA{
			0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2,
			2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0 };
		const std::array<int, 30> DIST_BASE{
			1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129,
			193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097,
			6145, 8193, 12289, 16385, 24577 };
		const std::array<int, 30> DIST_EXTRA{
			0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6,
			6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13 };

		Bytes inflate(const Bytes& input, std::size_t max_bytes = SIZE_MAX)
		{
			BitReader reader(input);
			Bytes out;
			bool last_block = false;

			// Cap the output so a hostile archive cannot make inflate
			// allocate unbounded memory (decompression-bomb guard).
			const auto append = [&out, max_bytes](char ch)
			{
				require(out.size() < max_bytes,
					"excel: decompressed data exceeds the entry size");
				out.push_back(ch);
			};

			do
			{
				last_block = reader.read(1) != 0;
				const unsigned type = reader.read(2);

				if (type == 0)
				{
					// Stored block: skip to the next byte boundary.
					reader.read((8 - (reader.bit_position() % 8)) % 8);
					const unsigned len = reader.read(16);
					const unsigned nlen = reader.read(16);
					require((len ^ 0xffffu) == nlen, "excel: bad stored block length");

					for (unsigned i = 0; i < len; ++i)
						append(static_cast<char>(reader.read(8)));
				}
				else if (type == 1 || type == 2)
				{
					Huffman literals;
					Huffman distances;

					if (type == 1)
					{
						std::array<unsigned char, 288> lengths{};
						for (int i = 0; i < 144; ++i) lengths[i] = 8;
						for (int i = 144; i < 256; ++i) lengths[i] = 9;
						for (int i = 256; i < 280; ++i) lengths[i] = 7;
						for (int i = 280; i < 288; ++i) lengths[i] = 8;
						literals.build(lengths.data(), lengths.size());

						std::array<unsigned char, 32> dist_lengths{};
						dist_lengths.fill(5);
						distances.build(dist_lengths.data(), dist_lengths.size());
					}
					else
					{
						const std::size_t hlit = reader.read(5) + 257;
						const std::size_t hdist = reader.read(5) + 1;
						const std::size_t hclen = reader.read(4) + 4;

						static const std::array<int, 19> order{
							16, 17, 18, 0, 8, 7, 9, 6, 10, 5,
							11, 4, 12, 3, 13, 2, 14, 1, 15 };
						std::array<unsigned char, 19> code_lengths{};
						for (std::size_t i = 0; i < hclen; ++i)
							code_lengths[static_cast<std::size_t>(order[i])] =
								static_cast<unsigned char>(reader.read(3));

						Huffman code_tree;
						code_tree.build(code_lengths.data(), code_lengths.size());

						std::vector<unsigned char> lengths;
						lengths.reserve(hlit + hdist);
						while (lengths.size() < hlit + hdist)
						{
							const int symbol = code_tree.decode(reader);
							if (symbol < 16)
							{
								lengths.push_back(static_cast<unsigned char>(symbol));
							}
							else if (symbol == 16)
							{
								require(!lengths.empty(), "excel: bad repeat code");
								const unsigned char previous = lengths.back();
								const int repeat = static_cast<int>(reader.read(2)) + 3;
								for (int i = 0; i < repeat; ++i)
									lengths.push_back(previous);
							}
							else if (symbol == 17)
							{
								const int repeat = static_cast<int>(reader.read(3)) + 3;
								for (int i = 0; i < repeat; ++i)
									lengths.push_back(0);
							}
							else
							{
								const int repeat = static_cast<int>(reader.read(7)) + 11;
								for (int i = 0; i < repeat; ++i)
									lengths.push_back(0);
							}
						}

						require(lengths.size() == hlit + hdist,
							"excel: overlong Huffman table");
						literals.build(lengths.data(), hlit);
						distances.build(lengths.data() + hlit, hdist);
					}

					for (;;)
					{
						const int symbol = literals.decode(reader);
						if (symbol < 256)
						{
							append(static_cast<char>(symbol));
							continue;
						}
						if (symbol == 256)
							break;

						require(symbol < 286, "excel: invalid length symbol");
						const std::size_t li = static_cast<std::size_t>(symbol - 257);
						const int length = LENGTH_BASE[li] +
							static_cast<int>(reader.read(
								static_cast<int>(LENGTH_EXTRA[li])));

						const int dsymbol = distances.decode(reader);
						require(dsymbol < 30, "excel: invalid distance symbol");
						const std::size_t di = static_cast<std::size_t>(dsymbol);
						const int distance = DIST_BASE[di] +
							static_cast<int>(reader.read(
								static_cast<int>(DIST_EXTRA[di])));

						require(distance > 0 &&
							static_cast<std::size_t>(distance) <= out.size(),
							"excel: deflate distance out of range");

						for (int i = 0; i < length; ++i)
							append(out[out.size() - static_cast<std::size_t>(distance)]);
					}
				}
				else
				{
					throw Invalid_Format("excel: unsupported deflate block type");
				}
			} while (!last_block);

			return out;
		}

		// ---- ZIP container ----

		struct ZipEntry
		{
			Bytes name{};
			unsigned method = 0;
			std::uint32_t crc = 0;
			std::size_t compressed_size = 0;
			std::size_t uncompressed_size = 0;
			std::size_t local_offset = 0;
		};

		std::vector<ZipEntry> zip_entries(const Bytes& data)
		{
			require(data.size() >= 22, "excel: not a ZIP package");

			std::size_t eocd = Bytes::npos;
			const std::size_t window = std::min<std::size_t>(data.size(), 66000);
			for (std::size_t back = 0; back <= window - 22; ++back)
			{
				const std::size_t at = data.size() - 22 - back;
				if (get32(data, at) == 0x06054b50u)
				{
					eocd = at;
					break;
				}
			}
			require(eocd != Bytes::npos, "excel: ZIP end record not found");

			const std::size_t count = get16(data, eocd + 10);
			std::size_t at = get32(data, eocd + 16);

			std::vector<ZipEntry> entries;
			entries.reserve(count);

			for (std::size_t i = 0; i < count; ++i)
			{
				require(get32(data, at) == 0x02014b50u,
					"excel: bad ZIP central directory");
				ZipEntry entry;
				entry.method = get16(data, at + 10);
				entry.crc = get32(data, at + 16);
				entry.compressed_size = get32(data, at + 20);
				entry.uncompressed_size = get32(data, at + 24);
				const std::size_t name_length = get16(data, at + 28);
				const std::size_t extra_length = get16(data, at + 30);
				const std::size_t comment_length = get16(data, at + 32);
				entry.local_offset = get32(data, at + 42);
				require(at + 46 + name_length + extra_length + comment_length <= data.size(),
					"excel: truncated ZIP central directory");

				entry.name = data.substr(at + 46, name_length);
				entries.push_back(std::move(entry));
				at += 46 + name_length + extra_length + comment_length;
			}

			return entries;
		}

		Bytes zip_read(const Bytes& data, const ZipEntry& entry)
		{
			require(get32(data, entry.local_offset) == 0x04034b50u,
				"excel: bad ZIP local header");
			const std::size_t name_length = get16(data, entry.local_offset + 26);
			const std::size_t extra_length = get16(data, entry.local_offset + 28);
			const std::size_t start = entry.local_offset + 30 +
				name_length + extra_length;
			require(start + entry.compressed_size <= data.size(),
				"excel: truncated ZIP entry");

			const Bytes raw = data.substr(start, entry.compressed_size);

			Bytes result;
			if (entry.method == 0)
				result = raw;
			else if (entry.method == 8)
			{
				result = inflate(raw, entry.uncompressed_size);
				require(result.size() == entry.uncompressed_size,
					"excel: deflate size mismatch");
			}
			else
				throw Invalid_Format("excel: unsupported ZIP compression method");

			// Verify the recorded CRC-32 so corrupt entries fail loudly
			// instead of silently returning damaged content.
			require(checksum::crc32(cppString(result)) == entry.crc,
				"excel: ZIP entry CRC mismatch");
			return result;
		}

		void zip_write_entry(Bytes& out, const Bytes& name, const Bytes& payload,
			std::vector<Bytes>& central)
		{
			const std::uint32_t crc = checksum::crc32(cppString(payload));
			const std::uint32_t size = static_cast<std::uint32_t>(payload.size());
			const std::uint32_t offset = static_cast<std::uint32_t>(out.size());

			put32(out, 0x04034b50u);
			put16(out, 20);
			put16(out, 0x0800u);   // UTF-8 names
			put16(out, 0);         // stored
			put16(out, 0);         // time
			put16(out, 0x21);      // date: 1980-01-01
			put32(out, crc);
			put32(out, size);
			put32(out, size);
			put16(out, static_cast<std::uint16_t>(name.size()));
			put16(out, 0);
			out += name;
			out += payload;

			Bytes record;
			put32(record, 0x02014b50u);
			put16(record, 20);
			put16(record, 20);
			put16(record, 0x0800u);
			put16(record, 0);
			put16(record, 0);
			put16(record, 0x21);
			put32(record, crc);
			put32(record, size);
			put32(record, size);
			put16(record, static_cast<std::uint16_t>(name.size()));
			put16(record, 0);
			put16(record, 0);
			put16(record, 0);
			put16(record, 0);
			put32(record, 0);
			put32(record, offset);
			record += name;
			central.push_back(std::move(record));
		}

		Bytes zip_finish(Bytes out, const std::vector<Bytes>& central)
		{
			const std::uint32_t directory_offset = static_cast<std::uint32_t>(out.size());
			for (const Bytes& record : central)
				out += record;

			const std::uint32_t directory_size =
				static_cast<std::uint32_t>(out.size()) - directory_offset;

			put32(out, 0x06054b50u);
			put16(out, 0);
			put16(out, 0);
			put16(out, static_cast<std::uint16_t>(central.size()));
			put16(out, static_cast<std::uint16_t>(central.size()));
			put32(out, directory_size);
			put32(out, directory_offset);
			put16(out, 0);
			return out;
		}

		// ---- minimal XML helpers ----

		Bytes xml_escape(const cppString& text)
		{
			Bytes out;
			const Bytes& value = text.s_str();
			for (char ch : value)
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

		unsigned hex_digit(char ch)
		{
			if (ch >= '0' && ch <= '9') return static_cast<unsigned>(ch - '0');
			if (ch >= 'a' && ch <= 'f') return static_cast<unsigned>(ch - 'a' + 10);
			if (ch >= 'A' && ch <= 'F') return static_cast<unsigned>(ch - 'A' + 10);
			return 0;
		}

		Bytes xml_unescape(const Bytes& text)
		{
			Bytes out;
			for (std::size_t i = 0; i < text.size(); ++i)
			{
				if (text[i] != '&')
				{
					out.push_back(text[i]);
					continue;
				}

				const std::size_t semi = text.find(';', i);
				if (semi == Bytes::npos || semi - i > 12)
				{
					out.push_back(text[i]);
					continue;
				}

				const Bytes entity = text.substr(i + 1, semi - i - 1);
				if (entity == "amp") out.push_back('&');
				else if (entity == "lt") out.push_back('<');
				else if (entity == "gt") out.push_back('>');
				else if (entity == "quot") out.push_back('"');
				else if (entity == "apos") out.push_back('\'');
				else if (entity.size() > 1 && entity[0] == '#')
				{
					unsigned code = 0;
					if (entity[1] == 'x' || entity[1] == 'X')
					{
						for (std::size_t k = 2; k < entity.size(); ++k)
							code = code * 16 + hex_digit(entity[k]);
					}
					else
					{
						for (std::size_t k = 1; k < entity.size(); ++k)
							if (std::isdigit(static_cast<unsigned char>(entity[k])))
								code = code * 10 +
									static_cast<unsigned>(entity[k] - '0');
					}

					// UTF-8 encode (replacement char for invalid code points).
					if (code == 0 || code > 0x10ffff ||
						(code >= 0xd800 && code <= 0xdfff))
						code = 0xfffd;

					if (code < 0x80)
						out.push_back(static_cast<char>(code));
					else if (code < 0x800)
					{
						out.push_back(static_cast<char>(0xc0 | (code >> 6)));
						out.push_back(static_cast<char>(0x80 | (code & 0x3f)));
					}
					else if (code < 0x10000)
					{
						out.push_back(static_cast<char>(0xe0 | (code >> 12)));
						out.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3f)));
						out.push_back(static_cast<char>(0x80 | (code & 0x3f)));
					}
					else
					{
						out.push_back(static_cast<char>(0xf0 | (code >> 18)));
						out.push_back(static_cast<char>(0x80 | ((code >> 12) & 0x3f)));
						out.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3f)));
						out.push_back(static_cast<char>(0x80 | (code & 0x3f)));
					}
				}
				else
				{
					out += text.substr(i, semi - i + 1);
				}

				i = semi;
			}
			return out;
		}

		// Collect complete elements with the given tag name, including their
		// start tag so attributes remain available.
		std::vector<Bytes> xml_elements(const Bytes& xml, const Bytes& tag)
		{
			std::vector<Bytes> result;
			const Bytes open = "<" + tag;
			const Bytes close = "</" + tag + ">";
			std::size_t at = 0;

			while ((at = xml.find(open, at)) != Bytes::npos)
			{
				const std::size_t after_name = at + open.size();
				if (after_name < xml.size() &&
					xml[after_name] != '>' && xml[after_name] != ' ' &&
					xml[after_name] != '/' && xml[after_name] != '\t' &&
					xml[after_name] != '\r' && xml[after_name] != '\n')
				{
					++at;
					continue;
				}

				// OOXML uses self-closing tags such as <sheet .../> and
				// <Relationship .../> — accept those without a close tag.
				const std::size_t gt = xml.find('>', after_name);
				if (gt == Bytes::npos)
					break;
				if (gt > after_name && xml[gt - 1] == '/')
				{
					result.push_back(xml.substr(at, gt + 1 - at));
					at = gt + 1;
					continue;
				}

				const std::size_t end = xml.find(close, gt);
				if (end == Bytes::npos)
					break;

				result.push_back(xml.substr(at, end + close.size() - at));
				at = end + close.size();
			}

			return result;
		}

		// Attribute value from the first start tag of an element fragment.
		// The attribute name must start after whitespace, so looking up
		// "m" cannot accidentally match "cm=" or "sheetId="-style names.
		// Scanning stays inside the start tag (before the first '>'),
		// without copying that prefix into a temporary buffer.
		Bytes xml_attribute(const Bytes& element, const Bytes& name)
		{
			const std::size_t gt = element.find('>');
			if (gt == Bytes::npos)
				return {};

			const Bytes needle = name + "=";
			std::size_t at = element.find(needle);
			while (at != Bytes::npos &&
				(at >= gt || (at != 0 && !std::isspace(
					static_cast<unsigned char>(element[at - 1])))))
			{
				at = element.find(needle, at + 1);
			}
			if (at == Bytes::npos || at >= gt)
				return {};

			at += needle.size();
			while (at < gt && std::isspace(
				static_cast<unsigned char>(element[at]))) ++at;
			if (at >= gt)
				return {};

			const char quote = element[at];
			if (quote != '"' && quote != '\'')
				return {};

			const std::size_t end = element.find(quote, at + 1);
			if (end == Bytes::npos || end > gt)
				return {};

			return xml_unescape(element.substr(at + 1, end - at - 1));
		}

		// Text between the first matching start tag and its close tag.
		// The tag name is boundary-checked (so "<v" cannot match "<value")
		// and self-closing tags such as <f t="shared"/> yield no text.
		Bytes xml_text(const Bytes& element, const Bytes& tag)
		{
			const Bytes open = "<" + tag;
			const Bytes close = "</" + tag + ">";
			std::size_t at = 0;

			while ((at = element.find(open, at)) != Bytes::npos)
			{
				const std::size_t after_name = at + open.size();
				if (after_name < element.size() &&
					element[after_name] != '>' &&
					element[after_name] != ' ' &&
					element[after_name] != '/' &&
					element[after_name] != '\t' &&
					element[after_name] != '\r' &&
					element[after_name] != '\n')
				{
					++at;
					continue;
				}

				const std::size_t gt = element.find('>', after_name);
				if (gt == Bytes::npos)
					return {};

				if (gt > after_name && element[gt - 1] == '/')
					return {};   // self-closing: no text

				const std::size_t end = element.find(close, gt);
				if (end == Bytes::npos)
					return {};

				return xml_unescape(element.substr(gt + 1, end - gt - 1));
			}
			return {};
		}

		Bytes number_to_text(double value)
		{
			std::ostringstream stream;
			stream.imbue(std::locale::classic());
			stream.precision(15);
			stream << value;
			return stream.str();
		}

		// Locale-independent double parsing: strtod would honour the global
		// locale (a comma decimal separator would silently truncate values).
		double parse_number(const Bytes& text)
		{
			require(!text.empty(), "excel: empty numeric value");

			std::istringstream stream{ std::string(text) };
			stream.imbue(std::locale::classic());
			double value = 0.0;
			stream >> value;
			require(!stream.fail(), "excel: invalid numeric value");
			return value;
		}

		// Locale-independent non-negative integer parsing; rejects anything
		// that is not pure digits (strtoull("") == 0 would silently accept
		// an empty <v> as shared-string index 0).
		std::size_t parse_index(const Bytes& text)
		{
			require(!text.empty() && text.size() <= 20,
				"excel: invalid numeric value");
			for (const char ch : text)
				require(ch >= '0' && ch <= '9',
					"excel: invalid numeric value");

			std::size_t value = 0;
			for (const char ch : text)
				value = value * 10 +
					static_cast<std::size_t>(ch - '0');
			return value;
		}
	}

	// ---- A1 reference helpers ----

	cppString column_name(std::size_t column)
	{
		if (column > 16383)
			throw Invalid_Argument("excel: column out of range");

		Bytes name;
		++column;
		while (column > 0)
		{
			--column;
			name.push_back(static_cast<char>('A' + column % 26));
			column /= 26;
		}
		std::reverse(name.begin(), name.end());
		return cppString(name);
	}

	std::size_t column_index(const cppString& name)
	{
		const Bytes& value = name.s_str();
		if (value.empty() || value.size() > 3)
			throw Invalid_Argument("excel: invalid column name");

		std::size_t result = 0;
		for (char ch : value)
		{
			if (!std::isalpha(static_cast<unsigned char>(ch)))
				throw Invalid_Argument("excel: invalid column name");

			const char upper = static_cast<char>(
				std::toupper(static_cast<unsigned char>(ch)));
			result = result * 26 + static_cast<std::size_t>(upper - 'A') + 1;
		}

		// A spreadsheet holds at most 16384 columns ("XFD"); keep
		// column_index symmetric with column_name's range check.
		if (result > 16384)
			throw Invalid_Argument("excel: column out of range");

		return result - 1;
	}

	CellRef parse_ref(const cppString& ref)
	{
		const Bytes& value = ref.s_str();
		std::size_t at = 0;
		if (at < value.size() && value[at] == '$') ++at;

		const std::size_t letters_start = at;
		while (at < value.size() &&
			std::isalpha(static_cast<unsigned char>(value[at]))) ++at;
		if (at == letters_start)
			throw Invalid_Argument("excel: reference has no column");

		const Bytes column = value.substr(letters_start, at - letters_start);
		if (at < value.size() && value[at] == '$') ++at;
		const std::size_t digits_start = at;
		while (at < value.size() &&
			std::isdigit(static_cast<unsigned char>(value[at]))) ++at;
		if (at != value.size() || at == digits_start)
			throw Invalid_Argument("excel: reference has no row");

		// Manual digit parsing: std::stoull would leak std::out_of_range on
		// absurd inputs, and a spreadsheet has at most 1048576 rows.
		if (at - digits_start > 7)
			throw Invalid_Argument("excel: row number out of range");

		std::size_t row = 0;
		for (std::size_t i = digits_start; i < at; ++i)
		{
			row = row * 10 + static_cast<std::size_t>(value[i] - '0');
			if (row > 1048576)
				throw Invalid_Argument("excel: row number out of range");
		}
		if (row == 0)
			throw Invalid_Argument("excel: row must be positive");

		return CellRef{ row - 1, column_index(cppString(column)) };
	}

	cppString format_ref(std::size_t row, std::size_t column)
	{
		return cppString(column_name(column).s_str() +
			std::to_string(row + 1));
	}

	// ---- Cell ----

	Cell Cell::string(const cppString& value)
	{
		Cell cell;
		cell.type = CellType::String;
		cell.text = value;
		return cell;
	}

	Cell Cell::numeric(double value)
	{
		Cell cell;
		cell.type = CellType::Number;
		cell.number = value;
		return cell;
	}

	Cell Cell::logical(bool value)
	{
		Cell cell;
		cell.type = CellType::Boolean;
		cell.boolean = value;
		return cell;
	}

	Cell Cell::formula_cell(const cppString& source, double cached)
	{
		Cell cell;
		cell.type = CellType::Formula;
		cell.formula = source;
		cell.text = source;
		cell.number = cached;
		return cell;
	}

	cppString Cell::display() const
	{
		switch (type)
		{
		case CellType::String: return text;
		case CellType::Number: return cppString(number_to_text(number));
		case CellType::Boolean: return cppString(boolean ? "TRUE" : "FALSE");
		case CellType::Formula: return cppString(number_to_text(number));
		default: return cppString{};
		}
	}

	// ---- Sheet ----

	Sheet::Sheet(cppString name) : m_name(std::move(name))
	{
	}

	void Sheet::set_name(cppString name)
	{
		if (name.s_str().empty())
			throw Invalid_Argument("excel: sheet name cannot be empty");
		m_name = std::move(name);
	}

	Cell Sheet::get(std::size_t row, std::size_t column) const
	{
		const auto it = m_cells.find({ row, column });
		return it == m_cells.end() ? Cell{} : it->second;
	}

	Cell Sheet::get(const CellRef& ref) const
	{
		return get(ref.row, ref.column);
	}

	Cell Sheet::get(const cppString& ref) const
	{
		return get(parse_ref(ref));
	}

	void Sheet::set(std::size_t row, std::size_t column, Cell cell)
	{
		// Single tree descent; operator[] would default-construct a cell
		// first and then move-assign over it.
		m_cells.insert_or_assign(
			std::make_pair(row, column), std::move(cell));
	}

	void Sheet::set(const CellRef& ref, Cell cell)
	{
		set(ref.row, ref.column, std::move(cell));
	}

	void Sheet::clear(std::size_t row, std::size_t column)
	{
		m_cells.erase({ row, column });
	}

	void Sheet::clear() noexcept
	{
		m_cells.clear();
	}

	std::size_t Sheet::row_count() const noexcept
	{
		if (m_cells.empty())
			return 0;

		std::size_t last = 0;
		for (const auto& entry : m_cells)
			last = std::max(last, entry.first.first);
		return last + 1;
	}

	std::size_t Sheet::column_count() const noexcept
	{
		if (m_cells.empty())
			return 0;

		std::size_t last = 0;
		for (const auto& entry : m_cells)
			last = std::max(last, entry.first.second);
		return last + 1;
	}

	cppString Sheet::to_csv(char delimiter) const
	{
		const std::size_t rows = row_count();
		const std::size_t columns = column_count();
		std::vector<std::vector<cppString>> table;
		table.reserve(rows);

		// The cell map is ordered row-major, so one linear walk covers the
		// populated rectangle without a per-cell lookup.
		auto it = m_cells.begin();
		for (std::size_t row = 0; row < rows; ++row)
		{
			std::vector<cppString> line(columns);
			while (it != m_cells.end() && it->first.first == row)
			{
				if (it->first.second < columns)
					line[it->first.second] = it->second.display();
				++it;
			}
			table.push_back(std::move(line));
		}

		return csv::write_rows(table, delimiter);
	}

	Sheet Sheet::from_csv(const cppString& name, const cppString& text,
		char delimiter)
	{
		Sheet sheet(name);
		const auto rows = csv::parse_rows(text, delimiter);
		for (std::size_t row = 0; row < rows.size(); ++row)
		{
			for (std::size_t column = 0; column < rows[row].size(); ++column)
				sheet.set(row, column, Cell::string(rows[row][column]));
		}
		return sheet;
	}

	// ---- Workbook ----

	std::size_t Workbook::add_sheet(const cppString& name)
	{
		if (name.s_str().empty())
			throw Invalid_Argument("excel: sheet name cannot be empty");
		if (sheet_index(name) != static_cast<std::size_t>(-1))
			throw Invalid_Argument("excel: duplicate sheet name");

		m_sheets.emplace_back(name);
		return m_sheets.size() - 1;
	}

	Sheet& Workbook::sheet(std::size_t index)
	{
		if (index >= m_sheets.size())
			throw Index_Out_Of_Range("excel: sheet index out of range");
		return m_sheets[index];
	}

	const Sheet& Workbook::sheet(std::size_t index) const
	{
		if (index >= m_sheets.size())
			throw Index_Out_Of_Range("excel: sheet index out of range");
		return m_sheets[index];
	}

	Sheet& Workbook::sheet(const cppString& name)
	{
		const std::size_t index = sheet_index(name);
		if (index == static_cast<std::size_t>(-1))
			throw Invalid_Argument("excel: sheet not found");
		return m_sheets[index];
	}

	const Sheet& Workbook::sheet(const cppString& name) const
	{
		const std::size_t index = sheet_index(name);
		if (index == static_cast<std::size_t>(-1))
			throw Invalid_Argument("excel: sheet not found");
		return m_sheets[index];
	}

	std::size_t Workbook::sheet_index(const cppString& name) const noexcept
	{
		for (std::size_t i = 0; i < m_sheets.size(); ++i)
			if (m_sheets[i].name() == name)
				return i;
		return static_cast<std::size_t>(-1);
	}

	Workbook Workbook::parse(const cppString& bytes)
	{
		const Bytes& data = bytes.s_str();
		const auto entries = zip_entries(data);

		std::map<Bytes, Bytes> parts;
		for (const ZipEntry& entry : entries)
			parts[entry.name] = zip_read(data, entry);

		const auto find_part = [&](const Bytes& name) -> const Bytes*
		{
			const auto it = parts.find(name);
			return it == parts.end() ? nullptr : &it->second;
		};

		const Bytes* workbook_xml = find_part("xl/workbook.xml");
		if (workbook_xml == nullptr)
			throw Invalid_Format("excel: workbook.xml missing");

		// Shared strings: concatenate all <t> runs inside every <si>.
		std::vector<cppString> shared;
		if (const Bytes* shared_xml = find_part("xl/sharedStrings.xml"))
		{
			for (const Bytes& si : xml_elements(*shared_xml, "si"))
			{
				Bytes text;
				for (const Bytes& t : xml_elements(si, "t"))
				{
					const std::size_t gt = t.find('>');
					const std::size_t close = t.rfind("</t>");
					if (gt != Bytes::npos && close != Bytes::npos && close > gt)
						text += xml_unescape(t.substr(gt + 1, close - gt - 1));
				}
				shared.emplace_back(text);
			}
		}

		// Relationship id -> worksheet part name.
		std::map<Bytes, Bytes> relationships;
		if (const Bytes* rels = find_part("xl/_rels/workbook.xml.rels"))
		{
			for (const Bytes& element : xml_elements(*rels, "Relationship"))
			{
				const Bytes id = xml_attribute(element, "Id");
				Bytes target = xml_attribute(element, "Target");
				if (id.empty() || target.empty())
					continue;

				while (!target.empty() && target[0] == '/')
					target.erase(target.begin());
				if (target.rfind("xl/", 0) != 0)
					target = "xl/" + target;
				relationships[id] = target;
			}
		}

		Workbook result;
		const auto sheets = xml_elements(*workbook_xml, "sheet");
		for (std::size_t index = 0; index < sheets.size(); ++index)
		{
			Bytes name = xml_attribute(sheets[index], "name");
			if (name.empty())
				name = "Sheet" + std::to_string(index + 1);

			Sheet sheet{ cppString(name) };
			const Bytes id = xml_attribute(sheets[index], "r:id");
			Bytes part_name;
			const auto rel = relationships.find(id);
			if (rel != relationships.end())
				part_name = rel->second;
			else
				part_name = "xl/worksheets/sheet" + std::to_string(index + 1) + ".xml";

			if (const Bytes* sheet_xml = find_part(part_name))
			{
				for (const Bytes& element : xml_elements(*sheet_xml, "c"))
				{
					const Bytes ref = xml_attribute(element, "r");
					if (ref.empty())
						continue;

					const CellRef cell_ref = parse_ref(cppString(ref));
					const Bytes type = xml_attribute(element, "t");
					const Bytes raw_value = xml_text(element, "v");
					const Bytes formula_text = xml_text(element, "f");

					Cell cell;
					if (!formula_text.empty())
					{
						const double cached = raw_value.empty()
							? 0.0
							: parse_number(raw_value);
						cell = Cell::formula_cell(cppString(formula_text), cached);
					}
					else if (type == "inlineStr")
					{
						Bytes text;
						for (const Bytes& t : xml_elements(element, "t"))
						{
							const std::size_t gt = t.find('>');
							const std::size_t close = t.rfind("</t>");
							if (gt != Bytes::npos && close != Bytes::npos && close > gt)
								text += xml_unescape(t.substr(gt + 1, close - gt - 1));
						}
						cell = Cell::string(cppString(text));
					}
					else if (type == "s")
					{
						const std::size_t shared_index =
							parse_index(raw_value);
						if (shared_index >= shared.size())
							throw Invalid_Format("excel: shared string index out of range");
						cell = Cell::string(shared[shared_index]);
					}
					else if (type == "b")
					{
						cell = Cell::logical(raw_value == "1" || raw_value == "true");
					}
					else if (type == "str" || type == "e")
					{
						cell = Cell::string(cppString(raw_value));
					}
					else if (!raw_value.empty())
					{
						cell = Cell::numeric(parse_number(raw_value));
					}

					sheet.set(cell_ref, std::move(cell));
				}
			}

			result.m_sheets.push_back(std::move(sheet));
		}

		if (result.sheet_count() == 0)
			throw Invalid_Format("excel: workbook has no sheets");

		return result;
	}

	cppString Workbook::dump() const
	{
		if (m_sheets.empty())
			throw Invalid_Operation("excel: cannot dump an empty workbook");

		Bytes content_types;
		content_types +=
			"<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\r\n"
			"<Types xmlns=\"http://schemas.openxmlformats.org/package/2006/content-types\">"
			"<Default Extension=\"rels\" ContentType=\"application/vnd.openxmlformats-package.relationships+xml\"/>"
			"<Default Extension=\"xml\" ContentType=\"application/xml\"/>"
			"<Override PartName=\"/xl/workbook.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml\"/>";
		for (std::size_t i = 0; i < m_sheets.size(); ++i)
		{
			content_types += "<Override PartName=\"/xl/worksheets/sheet" +
				std::to_string(i + 1) +
				".xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml\"/>";
		}
		content_types += "</Types>";

		const Bytes root_rels =
			"<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\r\n"
			"<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">"
			"<Relationship Id=\"rId1\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument\" Target=\"xl/workbook.xml\"/>"
			"</Relationships>";

		Bytes workbook_xml =
			"<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\r\n"
			"<workbook xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\" "
			"xmlns:r=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\"><sheets>";
		Bytes workbook_rels =
			"<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\r\n"
			"<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">";

		for (std::size_t i = 0; i < m_sheets.size(); ++i)
		{
			const std::string number = std::to_string(i + 1);
			workbook_xml += "<sheet name=\"" + xml_escape(m_sheets[i].name()) +
				"\" sheetId=\"" + number + "\" r:id=\"rId" + number + "\"/>";
			workbook_rels += "<Relationship Id=\"rId" + number +
				"\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet\""
				" Target=\"worksheets/sheet" + number + ".xml\"/>";
		}
		workbook_xml += "</sheets></workbook>";
		workbook_rels += "</Relationships>";

		Bytes zip;
		std::vector<Bytes> central;
		zip_write_entry(zip, "[Content_Types].xml", content_types, central);
		zip_write_entry(zip, "_rels/.rels", root_rels, central);
		zip_write_entry(zip, "xl/workbook.xml", workbook_xml, central);
		zip_write_entry(zip, "xl/_rels/workbook.xml.rels", workbook_rels, central);

		for (std::size_t i = 0; i < m_sheets.size(); ++i)
		{
			const Sheet& sheet = m_sheets[i];
			Bytes xml =
				"<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\r\n"
				"<worksheet xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\"><sheetData>";

			const std::size_t rows = sheet.row_count();
			const std::size_t columns = sheet.column_count();
			xml.reserve(xml.size() + 512 + sheet.m_cells.size() * 48);

			// The cell map is ordered row-major: one linear walk instead of
			// a per-cell tree lookup for every (row, column) position.
			auto cell_it = sheet.m_cells.begin();
			for (std::size_t row = 0; row < rows; ++row)
			{
				Bytes row_xml = "<row r=\"" + std::to_string(row + 1) + "\">";
				row_xml.reserve(256);

				cell_it = sheet.m_cells.lower_bound(
					std::make_pair(row, std::size_t{ 0 }));
				while (cell_it != sheet.m_cells.end() &&
					cell_it->first.first == row)
				{
					const Cell& cell = cell_it->second;
					const std::size_t column = cell_it->first.second;
					++cell_it;
					if (cell.type == CellType::Empty || column >= columns)
						continue;

					// Append style: build the A1 reference directly in the
					// output buffer instead of composing temporary strings.
					row_xml += "<c r=\"";
					{
						char letters[3];
						std::size_t letter_count = 0;
						std::size_t col = column;
						do
						{
							letters[letter_count++] =
								static_cast<char>('A' + col % 26);
							if (col < 26)
								break;
							col = col / 26 - 1;
						} while (letter_count < 3);
						while (letter_count > 0)
							row_xml.push_back(letters[--letter_count]);

						char digits[8];
						std::size_t digit_count = 0;
						std::size_t value = row + 1;
						do
						{
							digits[digit_count++] =
								static_cast<char>('0' + value % 10);
							value /= 10;
						} while (value > 0);
						while (digit_count > 0)
							row_xml.push_back(digits[--digit_count]);
					}
					row_xml += "\"";

					switch (cell.type)
					{
					case CellType::String:
						row_xml += " t=\"inlineStr\"><is><t>";
						row_xml += xml_escape(cell.text);
						row_xml += "</t></is>";
						break;
					case CellType::Number:
						row_xml += "><v>";
						row_xml += number_to_text(cell.number);
						row_xml += "</v>";
						break;
					case CellType::Boolean:
						row_xml += " t=\"b\"><v>";
						row_xml += Bytes(cell.boolean ? "1" : "0");
						row_xml += "</v>";
						break;
					case CellType::Formula:
						row_xml += "><f>";
						row_xml += xml_escape(cell.formula);
						row_xml += "</f><v>";
						row_xml += number_to_text(cell.number);
						row_xml += "</v>";
						break;
					default:
						break;
					}
					row_xml += "</c>";
				}
				row_xml += "</row>";
				xml += row_xml;
			}

			xml += "</sheetData></worksheet>";
			const Bytes name = "xl/worksheets/sheet" +
				std::to_string(i + 1) + ".xml";
			zip_write_entry(zip, name, xml, central);
		}

		return cppString(zip_finish(std::move(zip), central));
	}

	Workbook Workbook::load(const String& path)
	{
		return parse(cppString(file::read_bytes(path)));
	}

	void Workbook::save(const String& path) const
	{
		const cppString bytes = dump();
		file::write_bytes(path, bytes.s_str());
	}
}
