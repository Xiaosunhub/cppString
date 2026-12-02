// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_

#include "wpsword.h"
#include "checksum.h"
#include "file.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <limits>
#include <sstream>

namespace cppstr::wpsword
{
	namespace
	{
		using Bytes = String;

		void require(bool condition, const char* message)
		{
			if (!condition)
				throw Invalid_Format(message);
		}

		std::uint16_t get16(const Bytes& data, std::size_t at)
		{
			require(at + 2 <= data.size(), "wpsword: truncated ZIP structure");
			return static_cast<std::uint16_t>(
				static_cast<unsigned char>(data[at]) |
				(static_cast<unsigned char>(data[at + 1]) << 8));
		}

		std::uint32_t get32(const Bytes& data, std::size_t at)
		{
			require(at + 4 <= data.size(), "wpsword: truncated ZIP structure");
			std::uint32_t value = 0;
			for (int i = 0; i < 4; ++i)
				value |= static_cast<std::uint32_t>(
					static_cast<unsigned char>(data[at + i])) << (8 * i);
			return value;
		}

		// ---- ZIP central directory -----------------------------------------

		struct ZipEntry
		{
			Bytes name{};
			std::uint16_t method = 0;
			std::uint32_t crc = 0;
			std::uint32_t packed_size = 0;
			std::uint32_t unpacked_size = 0;
			std::uint32_t local_offset = 0;
		};

		std::vector<ZipEntry> zip_index(const Bytes& data)
		{
			const std::size_t minimum = 22;
			require(data.size() >= minimum, "wpsword: not a ZIP package");

			std::size_t eocd = Bytes::npos;
			const std::size_t floor = data.size() - minimum;
			for (std::size_t at = floor;; --at)
			{
				if (get32(data, at) == 0x06054b50)
				{
					eocd = at;
					break;
				}
				if (at == 0)
					break;
			}
			require(eocd != Bytes::npos, "wpsword: ZIP end record not found");

			const std::uint16_t count = get16(data, eocd + 10);
			const std::uint32_t directory_size = get32(data, eocd + 12);
			const std::uint32_t directory_offset = get32(data, eocd + 16);
			require(count != 0xffff && directory_size != 0xffffffff &&
				directory_offset != 0xffffffff,
				"wpsword: ZIP64 packages are not supported");
			require(static_cast<std::uint64_t>(directory_offset) + directory_size <=
				data.size(), "wpsword: ZIP directory out of range");

			std::vector<ZipEntry> entries;
			entries.reserve(count);
			std::size_t cursor = directory_offset;

			for (std::uint16_t i = 0; i < count; ++i)
			{
				require(get32(data, cursor) == 0x02014b50,
					"wpsword: bad central directory header");
				ZipEntry entry;
				entry.method = get16(data, cursor + 10);
				entry.crc = get32(data, cursor + 16);
				entry.packed_size = get32(data, cursor + 20);
				entry.unpacked_size = get32(data, cursor + 24);
				const std::uint16_t name_length = get16(data, cursor + 28);
				const std::uint16_t extra_length = get16(data, cursor + 30);
				const std::uint16_t comment_length = get16(data, cursor + 32);
				entry.local_offset = get32(data, cursor + 42);
				const std::size_t header_end = static_cast<std::size_t>(cursor) + 46 +
					name_length;
				require(header_end <= data.size(), "wpsword: truncated entry name");
				entry.name.assign(data.data() + cursor + 46, name_length);
				entries.push_back(std::move(entry));

				cursor += 46u + name_length + extra_length + comment_length;
				require(cursor <= data.size(), "wpsword: truncated directory");
			}
			return entries;
		}

		// ---- RFC 1951 inflate (stored / fixed / dynamic Huffman) -----------

		class BitReader
		{
			const unsigned char* m_data = nullptr;
			std::size_t m_size = 0;
			std::size_t m_pos = 0;
			unsigned m_bits = 0;
			int m_count = 0;

		public:
			explicit BitReader(const Bytes& data)
				: m_data(reinterpret_cast<const unsigned char*>(data.data())),
				  m_size(data.size())
			{
			}

			unsigned read(int count)
			{
				while (m_count < count)
				{
					require(m_pos < m_size, "wpsword: truncated deflate stream");
					m_bits |= static_cast<unsigned>(m_data[m_pos++]) << m_count;
					m_count += 8;
				}
				const unsigned value = m_bits & ((1u << count) - 1u);
				m_bits >>= count;
				m_count -= count;
				return value;
			}

			void align()
			{
				m_bits = 0;
				m_count = 0;
			}

			std::size_t remaining() const noexcept { return m_size - m_pos; }

			unsigned char raw_byte()
			{
				require(m_pos < m_size, "wpsword: truncated stored block");
				return m_data[m_pos++];
			}

			std::uint16_t raw16()
			{
				const unsigned low = raw_byte();
				const unsigned high = raw_byte();
				return static_cast<std::uint16_t>(low | (high << 8));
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
					require(lengths[i] <= 15, "wpsword: bad Huffman length");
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
				throw Invalid_Format("wpsword: invalid Huffman code");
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

		constexpr std::size_t MAX_INFLATE = 64u * 1024u * 1024u;

		Bytes inflate(const Bytes& input)
		{
			BitReader reader(input);
			Bytes out;
			out.reserve(std::min(input.size() * 3 + 64, MAX_INFLATE));
			bool last = false;

			const auto emit = [&out](char ch)
			{
				require(out.size() < MAX_INFLATE, "wpsword: inflated data too large");
				out.push_back(ch);
			};

			while (!last)
			{
				last = reader.read(1) != 0;
				const unsigned type = reader.read(2);

				if (type == 0)
				{
					reader.align();
					require(reader.remaining() >= 4, "wpsword: truncated stored block");
					const std::size_t length = reader.raw16();
					require(reader.remaining() >= static_cast<std::size_t>(length),
						"wpsword: truncated stored block");
					for (std::size_t i = 0; i < length; ++i)
						emit(static_cast<char>(reader.raw_byte()));
					continue;
				}

				Huffman literals;
				Huffman distances;

				if (type == 1)
				{
					std::array<unsigned char, 288> lengths{};
					for (std::size_t i = 0; i < 144; ++i) lengths[i] = 8;
					for (std::size_t i = 144; i < 256; ++i) lengths[i] = 9;
					for (std::size_t i = 256; i < 280; ++i) lengths[i] = 7;
					for (std::size_t i = 280; i < 288; ++i) lengths[i] = 8;
					literals.build(lengths.data(), lengths.size());
					std::array<unsigned char, 30> distances_lengths{};
					for (auto& value : distances_lengths) value = 5;
					distances.build(distances_lengths.data(), distances_lengths.size());
				}
				else if (type == 2)
				{
					const std::size_t hlit = reader.read(5) + 257;
					const std::size_t hdist = reader.read(5) + 1;
					const std::size_t hclen = reader.read(4) + 4;
					require(hlit <= 288 && hdist <= 32, "wpsword: bad Huffman table");
					const std::array<int, 19> order{
						16, 17, 18, 0, 8, 7, 9, 6, 10, 5,
						11, 4, 12, 3, 13, 2, 14, 1, 15 };
					std::array<unsigned char, 19> code_lengths{};
					for (std::size_t i = 0; i < hclen; ++i)
						code_lengths[static_cast<std::size_t>(order[i])] =
							static_cast<unsigned char>(reader.read(3));
					Huffman codes;
					codes.build(code_lengths.data(), code_lengths.size());

					std::array<unsigned char, 320> lengths{};
					std::size_t used = 0;
					while (used < hlit + hdist)
					{
						const int symbol = codes.decode(reader);
						if (symbol < 16)
						{
							require(used < hlit + hdist, "wpsword: Huffman overflow");
							lengths[used++] = static_cast<unsigned char>(symbol);
						}
						else if (symbol == 16)
						{
							require(used > 0, "wpsword: repeat without previous length");
							const std::size_t repeat = reader.read(2) + 3;
							require(used + repeat <= hlit + hdist,
								"wpsword: Huffman repeat overflow");
							const unsigned char value = lengths[used - 1];
							for (std::size_t i = 0; i < repeat; ++i) lengths[used++] = value;
						}
						else if (symbol == 17)
						{
							const std::size_t repeat = reader.read(3) + 3;
							require(used + repeat <= hlit + hdist,
								"wpsword: Huffman repeat overflow");
							for (std::size_t i = 0; i < repeat; ++i) lengths[used++] = 0;
						}
						else
						{
							const std::size_t repeat = reader.read(7) + 11;
							require(used + repeat <= hlit + hdist,
								"wpsword: Huffman repeat overflow");
							for (std::size_t i = 0; i < repeat; ++i) lengths[used++] = 0;
						}
					}
					literals.build(lengths.data(), hlit);
					distances.build(lengths.data() + hlit, hdist);
				}
				else
				{
					throw Invalid_Format("wpsword: reserved deflate block type");
				}

				for (;;)
				{
					const int symbol = literals.decode(reader);
					if (symbol < 256)
					{
						emit(static_cast<char>(symbol));
						continue;
					}
					if (symbol == 256)
						break;
					require(symbol <= 285, "wpsword: invalid length symbol");
					const std::size_t index = static_cast<std::size_t>(symbol - 257);
					const std::size_t length = static_cast<std::size_t>(LENGTH_BASE[index]) +
						reader.read(LENGTH_EXTRA[index]);
					const int distance_symbol = distances.decode(reader);
					require(distance_symbol < 30, "wpsword: invalid distance symbol");
					const std::size_t distance =
						static_cast<std::size_t>(DIST_BASE[distance_symbol]) +
						reader.read(DIST_EXTRA[distance_symbol]);
					require(distance <= out.size(), "wpsword: distance exceeds output");
					for (std::size_t i = 0; i < length; ++i)
					{
						const char ch = out[out.size() - distance];
						emit(ch);
					}
				}
			}
			return out;
		}

		Bytes zip_read(const Bytes& data, const ZipEntry& entry)
		{
			require(get32(data, entry.local_offset) == 0x04034b50,
				"wpsword: bad local file header");
			const std::uint16_t name_length = get16(data, entry.local_offset + 26);
			const std::uint16_t extra_length = get16(data, entry.local_offset + 28);
			const std::size_t start = static_cast<std::size_t>(entry.local_offset) +
				30u + name_length + extra_length;
			require(start + entry.packed_size <= data.size(),
				"wpsword: truncated ZIP entry");

			const Bytes packed = data.substr(start, entry.packed_size);
			Bytes plain;
			if (entry.method == 0)
				plain = packed;
			else if (entry.method == 8)
				plain = inflate(packed);
			else
				throw Invalid_Format("wpsword: unsupported ZIP compression method");

			require(plain.size() == entry.unpacked_size,
				"wpsword: unexpected entry size");
			require(cppstr::checksum::crc32(plain) == entry.crc,
				"wpsword: ZIP CRC check failed");
			return plain;
		}

		// ---- minimal XML helpers -------------------------------------------

		struct Span
		{
			std::size_t begin = 0;
			std::size_t end = 0;
			explicit operator bool() const noexcept { return end > begin; }
		};

		std::size_t skip_space(const Bytes& text, std::size_t at)
		{
			while (at < text.size() && std::isspace(static_cast<unsigned char>(text[at])))
				++at;
			return at;
		}

		Bytes tag_name(const Bytes& header)
		{
			if (header.size() < 2) return {};
			std::size_t at = 1;
			if (at < header.size() && header[at] == '/') ++at;
			const std::size_t start = at;
			while (at < header.size() &&
				!std::isspace(static_cast<unsigned char>(header[at])) &&
				header[at] != '/' && header[at] != '>')
				++at;
			return header.substr(start, at - start);
		}

		Bytes local_part(const Bytes& name)
		{
			const std::size_t colon = name.rfind(':');
			return colon == Bytes::npos ? name : name.substr(colon + 1);
		}

		bool header_is(const Bytes& header, const char* wanted)
		{
			return local_part(tag_name(header)) == wanted;
		}

		// Returns the tag header when `at` points at '<', otherwise empty.
		Span tag_header(const Bytes& text, std::size_t at)
		{
			// Declarations and comments are skipped as one token so callers
			// always advance past the '<' they found.
			if (at >= text.size() || text[at] != '<' || text[at + 1] == '!' ||
				text[at + 1] == '?')
				return Span{ at, at + 1 };
			const std::size_t end = text.find('>', at);
			require(end != Bytes::npos, "wpsword: unterminated XML tag");
			return Span{ at, end + 1 };
		}

		bool self_closing(const Bytes& header)
		{
			if (header.size() < 2) return false;
			std::size_t at = header.size() - 2;
			while (at > 0 && std::isspace(static_cast<unsigned char>(header[at]))) --at;
			return header[at] == '/';
		}

		// Parses the next attribute starting at `at`; `has_value` distinguishes
		// a bare XML flag from one with an explicit val attribute. Returns the
		// index just past the parsed attribute (or the original `at` if none).
		std::size_t next_attribute(const Bytes& header, std::size_t at,
			Bytes& name, Bytes& value, bool& has_value)
		{
			while (at < header.size() &&
				(std::isspace(static_cast<unsigned char>(header[at])) ||
				 header[at] == '<' || header[at] == '>' || header[at] == '/'))
				++at;
			if (at >= header.size()) return at;

			const std::size_t start = at;
			while (at < header.size() && header[at] != '=' &&
				header[at] != '>' && header[at] != '/' &&
				!std::isspace(static_cast<unsigned char>(header[at])))
				++at;
			if (at == start) return start + 1;
			name = header.substr(start, at - start);
			const std::size_t equal = skip_space(header, at);
			has_value = equal < header.size() && header[equal] == '=';
			value.clear();
			if (!has_value) return at;

			const std::size_t quote_at = skip_space(header, equal + 1);
			if (quote_at >= header.size() ||
				(header[quote_at] != '"' && header[quote_at] != '\''))
				return at;
			const char quote = header[quote_at];
			const std::size_t close = header.find(quote, quote_at + 1);
			require(close != Bytes::npos, "wpsword: unterminated XML attribute");
			value = header.substr(quote_at + 1, close - quote_at - 1);
			return close + 1;
		}

		Bytes attribute(const Bytes& header, const char* name)
		{
			std::size_t at = 0;
			while (at < header.size())
			{
				Bytes found;
				Bytes value;
				bool has_value = false;
				const std::size_t next = next_attribute(header, at, found, value, has_value);
				if (next <= at) break;
				if (has_value && local_part(found) == name) return value;
				at = next;
			}
			return {};
		}

		bool flag_on(const Bytes& block, const char* name)
		{
			// Scan tag by tag: Word writes <w:b/> for on and <w:b w:val="0"/>
			// for off. Looking for val inside the whole <w:rPr> block would
			// wrongly pick up the val of a neighbouring <w:i w:val="0"/>.
			std::size_t at = 0;
			while (at < block.size())
			{
				const std::size_t open = block.find('<', at);
				if (open == Bytes::npos) break;
				const Span header = tag_header(block, open);
				if (!bool(header) || header.end <= open)
				{
					at = open + 1;
					continue;
				}
				const Bytes tag = block.substr(header.begin,
					header.end - header.begin);
				std::size_t cursor = 0;
				while (cursor < tag.size())
				{
					Bytes found;
					Bytes value;
					bool has_value = false;
					const std::size_t next = next_attribute(tag, cursor,
						found, value, has_value);
					if (next <= cursor) break;
					if (local_part(found) == name)
					{
						if (!has_value) value = attribute(tag, "val");
						return !(value == "0" || value == "false" || value == "off");
					}
					cursor = next;
				}
				at = header.end;
			}
			return false;
		}

		void append_utf8(Bytes& out, unsigned codepoint)
		{
			require(codepoint <= 0x10ffff && !(codepoint >= 0xd800 && codepoint <= 0xdfff),
				"wpsword: invalid XML character reference");
			if (codepoint < 0x80)
				out.push_back(static_cast<char>(codepoint));
			else if (codepoint < 0x800)
			{
				out.push_back(static_cast<char>(0xc0 | (codepoint >> 6)));
				out.push_back(static_cast<char>(0x80 | (codepoint & 0x3f)));
			}
			else if (codepoint < 0x10000)
			{
				out.push_back(static_cast<char>(0xe0 | (codepoint >> 12)));
				out.push_back(static_cast<char>(0x80 | ((codepoint >> 6) & 0x3f)));
				out.push_back(static_cast<char>(0x80 | (codepoint & 0x3f)));
			}
			else
			{
				out.push_back(static_cast<char>(0xf0 | (codepoint >> 18)));
				out.push_back(static_cast<char>(0x80 | ((codepoint >> 12) & 0x3f)));
				out.push_back(static_cast<char>(0x80 | ((codepoint >> 6) & 0x3f)));
				out.push_back(static_cast<char>(0x80 | (codepoint & 0x3f)));
			}
		}

		Bytes decode_entities(const Bytes& text)
		{
			Bytes out;
			out.reserve(text.size());
			for (std::size_t at = 0; at < text.size();)
			{
				if (text[at] != '&')
				{
					out.push_back(text[at++]);
					continue;
				}
				const std::size_t end = text.find(';', at + 1);
				require(end != Bytes::npos && end - at <= 16,
					"wpsword: unterminated XML entity");
				const Bytes entity = text.substr(at + 1, end - at - 1);
				if (entity == "amp") out.push_back('&');
				else if (entity == "lt") out.push_back('<');
				else if (entity == "gt") out.push_back('>');
				else if (entity == "quot") out.push_back('"');
				else if (entity == "apos") out.push_back('\'');
				else if (entity.size() > 1 && entity[0] == '#')
				{
					const bool hex = entity[1] == 'x' || entity[1] == 'X';
					const Bytes digits = entity.substr(hex ? 2 : 1);
					require(!digits.empty(), "wpsword: empty character reference");
					unsigned value = 0;
					for (const char ch : digits)
					{
						unsigned digit = 0;
						if (ch >= '0' && ch <= '9') digit = static_cast<unsigned>(ch - '0');
						else if (hex && ch >= 'a' && ch <= 'f')
							digit = static_cast<unsigned>(ch - 'a' + 10);
						else if (hex && ch >= 'A' && ch <= 'F')
							digit = static_cast<unsigned>(ch - 'A' + 10);
						else
							throw Invalid_Format("wpsword: bad character reference");
						require(value <= (0x10ffffu - digit) / (hex ? 16u : 10u),
							"wpsword: character reference overflow");
						value = value * (hex ? 16u : 10u) + digit;
					}
					append_utf8(out, value);
				}
				else
					throw Invalid_Format("wpsword: unknown XML entity");
				at = end + 1;
			}
			return out;
		}

		// Finds the matching closing tag for an element starting at `start`.
		std::size_t element_end(const Bytes& text, std::size_t start, const char* name)
		{
			const Span header = tag_header(text, start);
			require(bool(header),"wpsword: malformed XML element");
			if (self_closing(text.substr(header.begin, header.end - header.begin)))
				return header.end;

			int depth = 0;
			for (std::size_t at = header.end; at < text.size();)
			{
				const std::size_t open = text.find('<', at);
				if (open == Bytes::npos) break;
				const Span tag = tag_header(text, open);
				require(bool(tag), "wpsword: unterminated XML element");
				const Bytes header_bytes = text.substr(tag.begin, tag.end - tag.begin);
				const bool closing = header_bytes.size() > 1 && header_bytes[1] == '/';
				if (header_is(header_bytes, name))
				{
					if (closing)
					{
						if (depth == 0) return tag.end;
						--depth;
					}
					else if (!self_closing(header_bytes))
						++depth;
				}
				at = tag.end;
			}
			throw Invalid_Format("wpsword: unclosed XML element");
		}

		// Iterates direct children of `content` whose local name equals `name`.
		template <class Visitor>
		void for_each_child(const Bytes& content, const char* name, Visitor visitor)
		{
			std::size_t at = 0;
			while (at < content.size())
			{
				const std::size_t open = content.find('<', at);
				if (open == Bytes::npos) return;
				const Span header = tag_header(content, open);
				const Bytes header_bytes = content.substr(header.begin,
					header.end - header.begin);
				if (header_is(header_bytes, name))
				{
					const std::size_t end = element_end(content, open, name);
					visitor(content.substr(open, end - open));
					at = end;
				}
				else
					at = header.end;
			}
		}

		Span child_block(const Bytes& content, const char* name)
		{
			std::size_t at = 0;
			while (at < content.size())
			{
				const std::size_t open = content.find('<', at);
				if (open == Bytes::npos) return {};
				const Span header = tag_header(content, open);
				const Bytes header_bytes = content.substr(header.begin,
					header.end - header.begin);
				if (header_is(header_bytes, name))
					return Span{ open, element_end(content, open, name) };
				at = header.end;
			}
			return {};
		}

		// Only <w:t>, <w:tab>, <w:br> and <w:cr> contribute visible text;
		// every other element (including <w:rPr>) is skipped entirely.
		Bytes collect_text(const Bytes& element)
		{
			Bytes out;
			const Span open = tag_header(element, 0);
			if (!open) return out;
			std::size_t at = open.end;
			while (at < element.size())
			{
				const std::size_t next = element.find('<', at);
				if (next == Bytes::npos) break;
				const Span header = tag_header(element, next);
				const Bytes header_bytes = element.substr(header.begin,
					header.end - header.begin);
				const Bytes name = local_part(tag_name(header_bytes));
				if (name == "t")
				{
					const std::size_t end = element_end(element, next, "t");
					const std::size_t close = element.rfind('<', end - 1);
					require(close >= header.end, "wpsword: malformed text element");
					out += decode_entities(element.substr(header.end,
						close - header.end));
					at = end;
				}
				else if (name == "tab" || name == "br" || name == "cr")
				{
					out.push_back(name == "tab" ? '\t' : '\n');
					at = self_closing(header_bytes) ? header.end :
						element_end(element, next, name.c_str());
				}
				else
					at = header.end;
			}
			return out;
		}

		// ---- document conversion -------------------------------------------

		Run parse_run(const Bytes& xml)
		{
			Run run;
			const Span properties = child_block(xml, "rPr");
			const Bytes props = properties ?
				xml.substr(properties.begin, properties.end - properties.begin) : Bytes{};
			run.bold = flag_on(props, "b");
			run.italic = flag_on(props, "i");
			run.underline = flag_on(props, "u");
			run.text = cppString(collect_text(xml));
			return run;
		}

		Paragraph parse_paragraph(const Bytes& xml)
		{
			Paragraph paragraph;
			const Span properties = child_block(xml, "pPr");
			Bytes props;
			if (properties)
				props = xml.substr(properties.begin, properties.end - properties.begin);

			const Span style = child_block(props, "pStyle");
			if (style)
			{
				const Span header = tag_header(props, style.begin);
				const Bytes header_bytes = props.substr(header.begin,
					header.end - header.begin);
				paragraph.style = cppString(attribute(header_bytes, "val"));
			}
			paragraph.kind = kind_from_style(paragraph.style);

			const bool numbered = bool(child_block(props, "numPr"));
			if (numbered)
			{
				const Span format = child_block(props, "numFmt");
				Bytes format_bytes;
				if (format)
				{
					const Span header = tag_header(props, format.begin);
					format_bytes = attribute(props.substr(header.begin,
						header.end - header.begin), "val");
				}
				paragraph.kind = format_bytes == "decimal" || format_bytes == "lowerLetter" ||
					format_bytes == "upperLetter" || format_bytes == "lowerRoman" ||
					format_bytes == "upperRoman"
					? ParagraphKind::ListNumber : ParagraphKind::ListBullet;
			}

			for_each_child(xml, "r", [&](const Bytes& run_xml)
			{
				const Run run = parse_run(run_xml);
				if (!run.text.empty())
					paragraph.runs.push_back(run);
			});

			return paragraph;
		}

		Table parse_table(const Bytes& xml)
		{
			Table table;
			for_each_child(xml, "tr", [&](const Bytes& row_xml)
			{
				std::vector<cppString> row;
				for_each_child(row_xml, "tc", [&](const Bytes& cell_xml)
				{
					Bytes text;
					for_each_child(cell_xml, "p", [&](const Bytes& paragraph_xml)
					{
						const Paragraph paragraph = parse_paragraph(paragraph_xml);
						if (!text.empty()) text.push_back('\n');
						text += static_cast<String>(paragraph.text());
					});
					row.emplace_back(text);
				});
				table.rows.push_back(std::move(row));
			});
			return table;
		}

		cppString markdown_escape(const cppString& text, bool table_cell = false)
		{
			const String source = static_cast<String>(text);
			String out;
			out.reserve(source.size());
			for (const char ch : source)
			{
				if (ch == '\\' || ch == '*' || ch == '_' || ch == '`' ||
					ch == '[' || ch == ']' || ch == '#' || ch == '|')
					out.push_back('\\');
				else if (table_cell && ch == '\n')
				{
					out += "<br>";
					continue;
				}
				out.push_back(ch);
			}
			return cppString(out);
		}
	}

	bool is_ooxml_package(const cppString& bytes) noexcept
	{
		if (bytes.size() < 4) return false;
		return bytes[0] == 'P' && bytes[1] == 'K' &&
			((bytes[2] == '\x03' && bytes[3] == '\x04') ||
			 (bytes[2] == '\x05' && bytes[3] == '\x06'));
	}

	ParagraphKind kind_from_style(const cppString& style)
	{
		String name = static_cast<String>(style);
		std::transform(name.begin(), name.end(), name.begin(), [](unsigned char ch)
		{
			return static_cast<char>(ch >= 'A' && ch <= 'Z' ? ch + 32 : ch);
		});
		name.erase(std::remove_if(name.begin(), name.end(), [](unsigned char ch)
		{
			return std::isspace(ch) || ch == '-' || ch == '_';
		}), name.end());

		if (name == "quote" || name == "quotation" || name == "引用") return ParagraphKind::Quote;
		if (name == "code" || name == "sourcecode" || name == "代码") return ParagraphKind::Code;
		if (name == "listnumber" || name == "listnumbering" || name == "编号列表")
			return ParagraphKind::ListNumber;
		if (name == "listbullet" || name == "listparagraph" || name == "列表")
			return ParagraphKind::ListBullet;
		if (name.rfind("heading", 0) == 0) name = name.substr(7);
		else if (name.rfind("h", 0) == 0 && name.size() == 2) name = name.substr(1);
		else if (name.rfind("\xe6\xa0\x87\xe9\xa2\x98", 0) == 0)
			name = name.substr(6);  // UTF-8 "标题"
		if (name.size() == 1 && name[0] >= '1' && name[0] <= '6')
			return static_cast<ParagraphKind>(
				static_cast<int>(ParagraphKind::Heading1) + name[0] - '1');
		return ParagraphKind::Normal;
	}

	cppString Run::markdown() const
	{
		const cppString escaped = markdown_escape(text);
		cppString out = escaped;
		if (bold) out = cppString("**") + out + "**";
		if (italic) out = cppString("*") + out + "*";
		if (underline) out = cppString("<u>") + out + "</u>";
		return out;
	}

	cppString Paragraph::text() const
	{
		String out;
		for (const Run& run : runs)
			out += static_cast<String>(run.text);
		return cppString(out);
	}

	cppString Paragraph::markdown() const
	{
		String body;
		for (const Run& run : runs)
			body += static_cast<String>(run.markdown());

		String prefix;
		switch (kind)
		{
		case ParagraphKind::Heading1: case ParagraphKind::Heading2:
		case ParagraphKind::Heading3: case ParagraphKind::Heading4:
		case ParagraphKind::Heading5: case ParagraphKind::Heading6:
		{
			const int level = static_cast<int>(kind) -
				static_cast<int>(ParagraphKind::Heading1) + 1;
			prefix.assign(static_cast<std::size_t>(level), '#');
			prefix.push_back(' ');
			break;
		}
		case ParagraphKind::Quote: prefix = "> "; break;
		case ParagraphKind::ListBullet: prefix = "- "; break;
		case ParagraphKind::ListNumber: prefix = "1. "; break;
		default: break;
		}
		return cppString(prefix + body);
	}

	std::size_t Table::column_count() const noexcept
	{
		std::size_t widest = 0;
		for (const auto& row : rows)
			widest = std::max(widest, row.size());
		return widest;
	}

	cppString Table::markdown() const
	{
		const std::size_t columns = column_count();
		if (rows.empty() || columns == 0) return cppString();

		String out;
		const auto emit_row = [&](const std::vector<cppString>& row)
		{
			out.push_back('|');
			for (std::size_t i = 0; i < columns; ++i)
			{
				out.push_back(' ');
				out += static_cast<String>(i < row.size() ?
					markdown_escape(row[i], true) : cppString());
				out += " |";
			}
			out.push_back('\n');
		};

		emit_row(rows.front());
		out.push_back('|');
		for (std::size_t i = 0; i < columns; ++i) out += " --- |";
		out.push_back('\n');
		for (std::size_t i = 1; i < rows.size(); ++i) emit_row(rows[i]);
		return cppString(out);
	}

	void Document::append_paragraph(Paragraph paragraph)
	{
		Block block;
		block.kind = Block::Kind::Paragraph;
		block.paragraph = std::move(paragraph);
		m_blocks.push_back(std::move(block));
	}

	void Document::append_table(Table table)
	{
		Block block;
		block.kind = Block::Kind::Table;
		block.table = std::move(table);
		m_blocks.push_back(std::move(block));
	}

	void Document::clear() noexcept
	{
		m_blocks.clear();
	}

	const Block& Document::block(std::size_t index) const
	{
		if (index >= m_blocks.size())
			throw Index_Out_Of_Range("wpsword: block index out of range");
		return m_blocks[index];
	}

	std::vector<Paragraph> Document::paragraphs() const
	{
		std::vector<Paragraph> result;
		result.reserve(m_blocks.size());
		for (const Block& item : m_blocks)
			if (item.kind == Block::Kind::Paragraph)
				result.push_back(item.paragraph);
		return result;
	}

	cppString Document::to_text() const
	{
		String out;
		for (const Block& item : m_blocks)
		{
			if (!out.empty()) out += "\n\n";
			if (item.kind == Block::Kind::Paragraph)
				out += static_cast<String>(item.paragraph.text());
			else
			{
				for (std::size_t row = 0; row < item.table.rows.size(); ++row)
				{
					if (row) out.push_back('\n');
					for (std::size_t column = 0;
						column < item.table.rows[row].size(); ++column)
					{
						if (column) out.push_back('\t');
						out += static_cast<String>(item.table.rows[row][column]);
					}
				}
			}
		}
		return cppString(out);
	}

	cppString Document::to_markdown() const
	{
		String out;
		for (const Block& item : m_blocks)
		{
			if (!out.empty()) out += "\n\n";
			if (item.kind == Block::Kind::Table)
			{
				const String table = static_cast<String>(item.table.markdown());
				out += table;
				if (!table.empty() && table.back() == '\n') out.pop_back();
			}
			else
			{
				const String text = static_cast<String>(item.paragraph.text());
				if (item.paragraph.kind == ParagraphKind::Code)
				{
					out += "```\n" + text + "\n```";
				}
				else
					out += static_cast<String>(item.paragraph.markdown());
			}
		}
		return cppString(out);
	}

	Document Document::parse(const cppString& bytes)
	{
		require(is_ooxml_package(bytes),
			"wpsword: legacy binary .doc/.wps or invalid package is not supported");
		const Bytes data(bytes.data(), bytes.size());
		const std::vector<ZipEntry> entries = zip_index(data);

		const ZipEntry* document_entry = nullptr;
		for (const ZipEntry& entry : entries)
		{
			if (entry.name == "word/document.xml")
			{
				document_entry = &entry;
				break;
			}
		}
		require(document_entry != nullptr, "wpsword: word/document.xml not found");

		const Bytes xml = zip_read(data, *document_entry);
		const Span body = child_block(xml, "body");
		require(bool(body), "wpsword: document body not found");
		const Bytes content = xml.substr(body.begin, body.end - body.begin);

		// Walk the body once so paragraphs and tables keep document order;
		// paragraphs nested inside tables belong to the table, not the body.
		Document ordered;
		std::size_t at = 0;
		while (at < content.size())
		{
			const std::size_t open = content.find('<', at);
			if (open == Bytes::npos) break;
			const Span header = tag_header(content, open);
			const Bytes header_bytes = content.substr(header.begin,
				header.end - header.begin);
			const Bytes name = local_part(tag_name(header_bytes));
			if (name == "p" || name == "tbl")
			{
				const std::size_t end = element_end(content, open, name.c_str());
				const Bytes element = content.substr(open, end - open);
				if (name == "p")
					ordered.append_paragraph(parse_paragraph(element));
				else
					ordered.append_table(parse_table(element));
				at = end;
			}
			else
				at = header.end;
		}
		return ordered;
	}

	Document Document::load(const String& path)
	{
		try
		{
			const Bytes bytes = cppstr::file::read_bytes(path);
			return parse(cppString(bytes));
		}
		catch (const Invalid_Format&)
		{
			throw;
		}
		catch (const std::exception& error)
		{
			throw Invalid_Operation(String("wpsword: cannot load document: ") +
				error.what());
		}
	}
}
