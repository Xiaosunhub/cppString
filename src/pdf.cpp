// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_

#include "pdf.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <map>
#include <utility>
#include <vector>

namespace cppstr::pdf
{
	namespace
	{
		using Bytes = String;

		constexpr std::size_t kMaxInflate = 256u * 1024u * 1024u; // 256 MiB guard

		void require(bool condition, const char* message)
		{
			if (!condition)
				throw Invalid_Format(message);
		}

		void arg_require(bool condition, const char* message)
		{
			if (!condition)
				throw Invalid_Argument(message);
		}

		// Dictionary keys are stored with a leading '/'; callers may pass
		// either form.
		String norm_key(const cppString& key)
		{
			String text = static_cast<String>(key);
			if (text.empty() || text[0] != '/')
				return "/" + text;
			return text;
		}

		String strip_slash(const String& name)
		{
			return !name.empty() && name[0] == '/' ? name.substr(1) : name;
		}

		bool is_white(char ch)
		{
			return ch == '\0' || ch == '\t' || ch == '\n' || ch == '\f' ||
				ch == '\r' || ch == ' ';
		}

		bool is_delimiter(char ch)
		{
			return ch == '(' || ch == ')' || ch == '<' || ch == '>' ||
				ch == '[' || ch == ']' || ch == '{' || ch == '}' ||
				ch == '/' || ch == '%';
		}

		bool is_regular(char ch)
		{
			return !is_white(ch) && !is_delimiter(ch);
		}

		bool is_digit(char ch)
		{
			return ch >= '0' && ch <= '9';
		}

		void skip_white(const Bytes& data, std::size_t& at)
		{
			while (at < data.size())
			{
				if (is_white(data[at]))
				{
					++at;
					continue;
				}
				// A % starts a comment running to the end of the line.
				if (data[at] == '%')
				{
					while (at < data.size() && data[at] != '\n' && data[at] != '\r')
						++at;
					continue;
				}
				break;
			}
		}

		// Matches a keyword only when a delimiter or whitespace follows.
		bool match_keyword(const Bytes& data, std::size_t& at, const char* word)
		{
			const std::size_t length = std::char_traits<char>::length(word);
			if (at + length > data.size()) return false;
			if (data.compare(at, length, word) != 0) return false;
			const std::size_t after = at + length;
			if (after < data.size() && is_regular(data[after])) return false;
			at = after;
			return true;
		}

		bool parse_ll(const Bytes& data, std::size_t& at, long long& value)
		{
			std::size_t cursor = at;
			bool negative = false;
			if (cursor < data.size() && (data[cursor] == '+' || data[cursor] == '-'))
			{
				negative = data[cursor] == '-';
				++cursor;
			}
			if (cursor >= data.size() || !is_digit(data[cursor])) return false;
			long long result = 0;
			while (cursor < data.size() && is_digit(data[cursor]))
			{
				result = result * 10 + (data[cursor] - '0');
				++cursor;
			}
			value = negative ? -result : result;
			at = cursor;
			return true;
		}

		int hex_value(char ch)
		{
			if (ch >= '0' && ch <= '9') return ch - '0';
			if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
			if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
			return -1;
		}

		// ------------------------------------------------------------------
		// UTF-8 helpers
		// ------------------------------------------------------------------

		void append_utf8(String& out, unsigned int code)
		{
			if (code < 0x80)
			{
				out.push_back(static_cast<char>(code));
			}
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
		}

		String utf16be_to_utf8(const Bytes& bytes)
		{
			String out;
			std::size_t at = 0;
			if (bytes.size() >= 2 &&
				static_cast<unsigned char>(bytes[0]) == 0xFE &&
				static_cast<unsigned char>(bytes[1]) == 0xFF)
				at = 2;
			while (at + 1 < bytes.size())
			{
				const unsigned int high = (static_cast<unsigned char>(bytes[at]) << 8) |
					static_cast<unsigned char>(bytes[at + 1]);
				at += 2;
				unsigned int code = high;
				if (high >= 0xD800 && high <= 0xDBFF && at + 1 < bytes.size())
				{
					const unsigned int low = (static_cast<unsigned char>(bytes[at]) << 8) |
						static_cast<unsigned char>(bytes[at + 1]);
					if (low >= 0xDC00 && low <= 0xDFFF)
					{
						code = 0x10000 + ((high - 0xD800) << 10) + (low - 0xDC00);
						at += 2;
					}
				}
				append_utf8(out, code);
			}
			return out;
		}

		// Windows-1252 specials for 0x80..0x9F (nullptr = undefined slot).
		const char* const kWinAnsi[32] =
		{
			"\xE2\x82\xAC", nullptr, "\xE2\x80\x9A", "\xC6\x92",
			"\xE2\x80\x9E", "\xE2\x80\xA6", "\xE2\x80\xA0", "\xE2\x80\xA1",
			"\xCB\x86", "\xE2\x80\xB0", "\xC5\xA0", "\xE2\x80\xB9",
			"\xC5\x92", nullptr, "\xC5\xBD", nullptr,
			nullptr, "\xE2\x80\x98", "\xE2\x80\x99", "\xE2\x80\x9C",
			"\xE2\x80\x9D", "\xE2\x80\xA2", "\xE2\x80\x93", "\xE2\x80\x94",
			"\xCB\x9C", "\xE2\x84\xA2", "\xC5\xA1", "\xE2\x80\xBA",
			"\xC5\x93", nullptr, "\xC5\xBE", "\xC5\xB8"
		};

		String latin1_to_utf8(const Bytes& bytes)
		{
			String out;
			for (const char raw : bytes)
			{
				const unsigned char ch = static_cast<unsigned char>(raw);
				if (ch < 0x80)
					out.push_back(static_cast<char>(ch));
				else if (ch < 0xA0 && kWinAnsi[ch - 0x80] != nullptr)
					out += kWinAnsi[ch - 0x80];
				else
					append_utf8(out, ch);
			}
			return out;
		}

		// ------------------------------------------------------------------
		// Inflate (RFC 1951)
		// ------------------------------------------------------------------

		class Bit_Reader
		{
		public:
			explicit Bit_Reader(const Bytes& data) : data_(data) {}

			int bit()
			{
				if (byte_ >= data_.size())
					throw Invalid_Format("pdf: truncated deflate stream");
				const int value = (static_cast<unsigned char>(data_[byte_]) >> bit_) & 1;
				if (++bit_ == 8)
				{
					bit_ = 0;
					++byte_;
				}
				return value;
			}

			int bits(int count)
			{
				int value = 0;
				for (int i = 0; i < count; ++i)
					value |= bit() << i;
				return value;
			}

		void align()
		{
			if (bit_ != 0)
			{
				bit_ = 0;
				++byte_;
			}
		}

		// Skips whole bytes (used for the zlib wrapper header).
		void skip_bytes(std::size_t count) { byte_ += count; }

			char take_byte()
			{
				if (byte_ >= data_.size())
					throw Invalid_Format("pdf: truncated stored block");
				return data_[byte_++];
			}

		private:
			const Bytes& data_;
			std::size_t byte_ = 0;
			int bit_ = 0;
		};

		struct Huffman_Table
		{
			std::array<int, 16> counts{};
			std::vector<int> symbols{};

			bool empty() const
			{
				for (int count : counts)
					if (count != 0) return false;
				return true;
			}

			int decode(Bit_Reader& bits) const
			{
				int index = 0;
				int first = 0;
				int code = 0;
				for (int len = 1; len <= 15; ++len)
				{
					code |= bits.bit();
					const int count = counts[static_cast<std::size_t>(len)];
					if (code - first < count)
						return symbols[static_cast<std::size_t>(index + (code - first))];
					index += count;
					first = (first + count) << 1;
					code <<= 1;
				}
				throw Invalid_Format("pdf: bad deflate code");
			}
		};

		Huffman_Table build_table(const int* lengths, int count)
		{
			Huffman_Table table;
			for (int i = 0; i < count; ++i)
				++table.counts[static_cast<std::size_t>(lengths[i])];
			table.counts[0] = 0;
			int total = 0;
			for (int len = 1; len <= 15; ++len)
			{
				total += table.counts[static_cast<std::size_t>(len)];
				table.symbols.resize(static_cast<std::size_t>(total));
			}
			std::array<int, 16> offsets{};
			int sum = 0;
			for (int len = 1; len <= 15; ++len)
			{
				offsets[static_cast<std::size_t>(len)] = sum;
				sum += table.counts[static_cast<std::size_t>(len)];
			}
			for (int i = 0; i < count; ++i)
				if (lengths[i] != 0)
					table.symbols[static_cast<std::size_t>(
						offsets[static_cast<std::size_t>(lengths[i])]++)] = i;
			return table;
		}

		const int kLengthBase[29] =
		{
			3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
			35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258
		};
		const int kLengthExtra[29] =
		{
			0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2,
			3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0
		};
		const int kDistBase[30] =
		{
			1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193,
			257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145,
			8193, 12289, 16385, 24577
		};
		const int kDistExtra[30] =
		{
			0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6,
			7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13
		};

		void inflate_block(Bit_Reader& bits, const Huffman_Table& lit,
			const Huffman_Table& dist, String& out)
		{
			for (;;)
			{
				const int symbol = lit.decode(bits);
				if (symbol < 256)
				{
					out.push_back(static_cast<char>(symbol));
				}
				else if (symbol == 256)
				{
					return;
				}
				else
				{
					const int length_index = symbol - 257;
					require(length_index < 29, "pdf: bad deflate length code");
					const int length = kLengthBase[length_index] +
						bits.bits(kLengthExtra[length_index]);
					const int dist_index = dist.decode(bits);
					require(dist_index < 30, "pdf: bad deflate distance code");
					const int distance = kDistBase[dist_index] +
						bits.bits(kDistExtra[dist_index]);
					require(out.size() >= static_cast<std::size_t>(distance),
						"pdf: deflate distance too far back");
					const std::size_t start = out.size() -
						static_cast<std::size_t>(distance);
					for (int i = 0; i < length; ++i)
						out.push_back(out[start + static_cast<std::size_t>(i)]);
				}
				if (out.size() > kMaxInflate)
					throw Invalid_Format("pdf: inflate output exceeds limit");
			}
		}

		Bytes inflate_bytes(const Bytes& packed)
		{
			// FlateDecode payloads are usually zlib-wrapped (RFC 1950):
			// a 2-byte header, raw deflate, then a trailing Adler-32.
			// Detect the wrapper and skip it; a raw deflate stream
			// whose first byte would collide with the zlib signature is
			// rare in practice and still decodes the same way here.
			std::size_t wrapper = 0;
			if (packed.size() >= 2)
			{
				const unsigned int cmf =
					static_cast<unsigned char>(packed[0]);
				const unsigned int flg =
					static_cast<unsigned char>(packed[1]);
				if ((cmf & 0x0F) == 8 && ((cmf << 8) | flg) % 31 == 0)
					wrapper = 2;
			}
			String out;
			Bit_Reader bits(packed);
			bits.skip_bytes(wrapper);
			bool final_block = false;
			do
			{
				final_block = bits.bit() != 0;
				const int type = bits.bits(2);
				if (type == 0)
				{
					bits.align();
					const int length = bits.bits(16);
					const int inverse = bits.bits(16);
					require((length ^ 0xFFFF) == inverse,
						"pdf: stored block length mismatch");
					for (int i = 0; i < length; ++i)
						out.push_back(bits.take_byte());
				}
				else if (type == 1)
				{
					int lengths[288];
					for (int i = 0; i < 144; ++i) lengths[i] = 8;
					for (int i = 144; i < 256; ++i) lengths[i] = 9;
					for (int i = 256; i < 280; ++i) lengths[i] = 7;
					for (int i = 280; i < 288; ++i) lengths[i] = 8;
					const Huffman_Table lit = build_table(lengths, 288);
					int dist_lengths[30];
					for (int& value : dist_lengths) value = 5;
					const Huffman_Table dist = build_table(dist_lengths, 30);
					inflate_block(bits, lit, dist, out);
				}
				else if (type == 2)
				{
					const int hlit = bits.bits(5) + 257;
					const int hdist = bits.bits(5) + 1;
					const int hclen = bits.bits(4) + 4;
					static constexpr int kOrder[19] =
					{
						16, 17, 18, 0, 8, 7, 9, 6, 10, 5,
						11, 4, 12, 3, 13, 2, 14, 1, 15
					};
					int code_lengths[19] = {};
					for (int i = 0; i < hclen; ++i)
						code_lengths[kOrder[i]] = bits.bits(3);
					const Huffman_Table code_table = build_table(code_lengths, 19);
					std::vector<int> lengths(static_cast<std::size_t>(hlit + hdist), 0);
					std::size_t index = 0;
					while (index < lengths.size())
					{
						const int symbol = code_table.decode(bits);
						if (symbol < 16)
						{
							lengths[index++] = symbol;
						}
						else if (symbol == 16)
						{
							require(index > 0, "pdf: deflate repeat without previous length");
							const int previous = lengths[index - 1];
							const int repeat = 3 + bits.bits(2);
							for (int i = 0; i < repeat && index < lengths.size(); ++i)
								lengths[index++] = previous;
						}
						else if (symbol == 17)
						{
							index += static_cast<std::size_t>(3 + bits.bits(3));
						}
						else
						{
							index += static_cast<std::size_t>(11 + bits.bits(7));
						}
						require(index <= lengths.size(), "pdf: deflate length overflow");
					}
					const Huffman_Table lit = build_table(lengths.data(), hlit);
					const Huffman_Table dist = build_table(lengths.data() + hlit, hdist);
					require(!lit.empty(), "pdf: empty deflate literal table");
					inflate_block(bits, lit, dist, out);
				}
				else
					throw Invalid_Format("pdf: unsupported deflate block type");
				if (out.size() > kMaxInflate)
					throw Invalid_Format("pdf: inflate output exceeds limit");
			} while (!final_block);
			return out;
		}

		// ------------------------------------------------------------------
		// Token parsing (names, strings, numbers, objects)
		// ------------------------------------------------------------------

		String parse_name_raw(const Bytes& data, std::size_t& at)
		{
			require(at < data.size() && data[at] == '/', "pdf: expected a name");
			++at;
			String out;
			while (at < data.size() && is_regular(data[at]))
			{
				const char ch = data[at];
				if (ch == '#' && at + 2 < data.size())
				{
					const int high = hex_value(data[at + 1]);
					const int low = hex_value(data[at + 2]);
					if (high >= 0 && low >= 0)
					{
						out.push_back(static_cast<char>((high << 4) | low));
						at += 3;
						continue;
					}
				}
				out.push_back(ch);
				++at;
			}
			return out;
		}

		String parse_literal(const Bytes& data, std::size_t& at)
		{
			require(at < data.size() && data[at] == '(', "pdf: expected a literal string");
			++at;
			String out;
			int depth = 1;
			while (at < data.size())
			{
				const char ch = data[at++];
				if (ch == '\\')
				{
					if (at >= data.size()) break;
					const char escape = data[at++];
					switch (escape)
					{
					case 'n': out.push_back('\n'); break;
					case 'r': out.push_back('\r'); break;
					case 't': out.push_back('\t'); break;
					case 'b': out.push_back('\b'); break;
					case 'f': out.push_back('\f'); break;
					case '(': out.push_back('('); break;
					case ')': out.push_back(')'); break;
					case '\\': out.push_back('\\'); break;
					case '\n': break; // line continuation
					case '\r':
						if (at < data.size() && data[at] == '\n') ++at;
						break;
					default:
						if (escape >= '0' && escape <= '7')
						{
							int value = escape - '0';
							int digits = 1;
							while (digits < 3 && at < data.size() &&
								data[at] >= '0' && data[at] <= '7')
							{
								value = value * 8 + (data[at] - '0');
								++at;
								++digits;
							}
							out.push_back(static_cast<char>(value));
						}
						else
							out.push_back(escape);
						break;
					}
				}
				else if (ch == '(')
				{
					++depth;
					out.push_back('(');
				}
				else if (ch == ')')
				{
					if (--depth == 0) return out;
					out.push_back(')');
				}
				else if (ch == '\r')
				{
					out.push_back('\n');
					if (at < data.size() && data[at] == '\n') ++at;
				}
				else
					out.push_back(ch);
			}
			throw Invalid_Format("pdf: unterminated literal string");
		}

		String parse_hex(const Bytes& data, std::size_t& at)
		{
			require(at < data.size() && data[at] == '<', "pdf: expected a hex string");
			++at;
			String out;
			int pending = -1;
			while (at < data.size())
			{
				const char ch = data[at++];
				if (ch == '>') return out;
				if (is_white(ch)) continue;
				const int value = hex_value(ch);
				require(value >= 0, "pdf: bad hex digit");
				if (pending < 0)
					pending = value;
				else
				{
					out.push_back(static_cast<char>((pending << 4) | value));
					pending = -1;
				}
			}
			throw Invalid_Format("pdf: unterminated hex string");
		}

		// Locale-independent number parsing.
		bool parse_double_raw(const Bytes& data, std::size_t& at, double& value)
		{
			const std::size_t start = at;
			bool negative = false;
			if (at < data.size() && (data[at] == '+' || data[at] == '-'))
			{
				negative = data[at] == '-';
				++at;
			}
			long long integer = 0;
			bool any = false;
			while (at < data.size() && is_digit(data[at]))
			{
				integer = integer * 10 + (data[at] - '0');
				++at;
				any = true;
			}
			double result = static_cast<double>(integer);
			if (at < data.size() && data[at] == '.')
			{
				++at;
				double scale = 0.1;
				while (at < data.size() && is_digit(data[at]))
				{
					result += static_cast<double>(data[at] - '0') * scale;
					scale *= 0.1;
					++at;
					any = true;
				}
			}
			if (!any)
			{
				at = start;
				return false;
			}
			if (at < data.size() && (data[at] == 'e' || data[at] == 'E'))
			{
				const std::size_t save = at;
				++at;
				bool exp_negative = false;
				if (at < data.size() && (data[at] == '+' || data[at] == '-'))
				{
					exp_negative = data[at] == '-';
					++at;
				}
				if (at < data.size() && is_digit(data[at]))
				{
					int exponent = 0;
					while (at < data.size() && is_digit(data[at]))
					{
						exponent = exponent * 10 + (data[at] - '0');
						++at;
					}
					double factor = 1.0;
					for (int i = 0; i < exponent; ++i)
						factor *= 10.0;
					result = exp_negative ? result / factor : result * factor;
				}
				else
					at = save;
			}
			value = negative ? -result : result;
			return true;
		}

		Object parse_value(const Bytes& data, std::size_t& at);

		Object parse_dictionary(const Bytes& data, std::size_t& at)
		{
			require(at + 1 < data.size() && data[at] == '<' && data[at + 1] == '<',
				"pdf: expected a dictionary");
			at += 2;
			Object dict = Object::dictionary();
			for (;;)
			{
				skip_white(data, at);
				require(at + 1 < data.size(), "pdf: unterminated dictionary");
				if (data[at] == '>' && data[at + 1] == '>')
				{
					at += 2;
					return dict;
				}
				cppString key = cppString("/" + parse_name_raw(data, at));
				Object value = parse_value(data, at);
				dict[key] = std::move(value);
			}
		}

		Object parse_array(const Bytes& data, std::size_t& at)
		{
			require(at < data.size() && data[at] == '[', "pdf: expected an array");
			++at;
			Object array = Object::make_array();
			for (;;)
			{
				skip_white(data, at);
				require(at < data.size(), "pdf: unterminated array");
				if (data[at] == ']')
				{
					++at;
					return array;
				}
				Object value = parse_value(data, at);
				array.push_back(std::move(value));
			}
		}

		Object parse_value(const Bytes& data, std::size_t& at)
		{
			skip_white(data, at);
			require(at < data.size(), "pdf: unexpected end of object data");
			const char ch = data[at];
			if (ch == '/')
				return Object::name(cppString("/" + parse_name_raw(data, at)));
			if (ch == '(')
				return Object::string(cppString(parse_literal(data, at)));
			if (ch == '<')
			{
				if (at + 1 < data.size() && data[at + 1] == '<')
					return parse_dictionary(data, at);
				return Object::string(cppString(parse_hex(data, at)));
			}
			if (ch == '[')
				return parse_array(data, at);
			if (match_keyword(data, at, "true")) return Object::boolean(true);
			if (match_keyword(data, at, "false")) return Object::boolean(false);
			if (match_keyword(data, at, "null")) return Object();
			if (is_digit(ch) || ch == '+' || ch == '-' || ch == '.')
			{
				const std::size_t start = at;
				long long number = 0;
				if (parse_ll(data, at, number))
				{
					const std::size_t after_number = at;
					// An "N G R" reference: a second integer then the R keyword.
					std::size_t cursor = after_number;
					skip_white(data, cursor);
					long long generation = 0;
					if (parse_ll(data, cursor, generation))
					{
						std::size_t reference_at = cursor;
						skip_white(data, reference_at);
						if (match_keyword(data, reference_at, "R"))
						{
							at = reference_at;
							return Object::reference(Ref{
								static_cast<int>(number),
								static_cast<int>(generation) });
						}
					}
					// A real number carries a '.' or an exponent.
					std::size_t probe = start;
					double real = 0.0;
					if (parse_double_raw(data, probe, real) && probe > after_number)
					{
						at = probe;
						return Object::real(real);
					}
					at = after_number;
					return Object::integer(number);
				}
				double real = 0.0;
				at = start;
				if (parse_double_raw(data, at, real))
					return Object::real(real);
				throw Invalid_Format("pdf: malformed number");
			}
			throw Invalid_Format("pdf: unexpected token in object data");
		}

		struct Raw_Object
		{
			int number = 0;
			int generation = 0;
			Object value{};
		};

		Raw_Object parse_object_at(const Bytes& data, long long offset)
		{
			require(offset >= 0 && offset < static_cast<long long>(data.size()),
				"pdf: object offset out of range");
			std::size_t at = static_cast<std::size_t>(offset);
			skip_white(data, at);
			long long number = 0;
			long long generation = 0;
			require(parse_ll(data, at, number), "pdf: malformed object header");
			skip_white(data, at);
			require(parse_ll(data, at, generation), "pdf: malformed object header");
			skip_white(data, at);
			require(match_keyword(data, at, "obj"), "pdf: 'obj' keyword expected");
			Object value = parse_value(data, at);
			skip_white(data, at);
			if (match_keyword(data, at, "stream"))
			{
				require(value.is_dictionary(), "pdf: stream without dictionary");
				// Exactly one EOL sits between the keyword and the data.
				if (at < data.size() && data[at] == '\r') ++at;
				if (at < data.size() && data[at] == '\n') ++at;
				Bytes payload;
				bool resolved = false;
				if (const Object* length = value.find("/Length");
					length != nullptr && length->is_integer())
				{
					const long long declared = length->as_integer();
					if (declared >= 0 &&
						at + static_cast<std::size_t>(declared) <= data.size() &&
						data.compare(at + static_cast<std::size_t>(declared),
							9, "endstream") == 0)
					{
						payload = data.substr(at, static_cast<std::size_t>(declared));
						resolved = true;
					}
				}
				if (!resolved)
				{
					const std::size_t end = data.find("endstream", at);
					require(end != Bytes::npos, "pdf: unterminated stream");
					std::size_t stop = end;
					if (stop > at && data[stop - 1] == '\n') --stop;
					if (stop > at && data[stop - 1] == '\r') --stop;
					payload = data.substr(at, stop - at);
				}
				value = Object::stream(std::move(value), cppString(std::move(payload)));
			}
			return Raw_Object{ static_cast<int>(number),
				static_cast<int>(generation), std::move(value) };
		}

		// ------------------------------------------------------------------
		// Serialization helpers
		// ------------------------------------------------------------------

		String escape_string(const String& text)
		{
			String out;
			for (const char raw : text)
			{
				const unsigned char ch = static_cast<unsigned char>(raw);
				if (raw == '\\' || raw == '(' || raw == ')')
				{
					out.push_back('\\');
					out.push_back(raw);
				}
				else if (ch < 0x20 || ch > 0x7E)
				{
					char buffer[8];
					std::snprintf(buffer, sizeof buffer, "\\%03o", ch);
					out += buffer;
				}
				else
					out.push_back(raw);
			}
			return out;
		}

		String escape_name(String name)
		{
			name = strip_slash(name);
			String out;
			for (const char raw : name)
			{
				const unsigned char ch = static_cast<unsigned char>(raw);
				if (ch < 0x21 || ch > 0x7E || is_delimiter(raw))
				{
					char buffer[8];
					std::snprintf(buffer, sizeof buffer, "#%02X", ch);
					out += buffer;
				}
				else
					out.push_back(raw);
			}
			return out;
		}

		String format_real(double value)
		{
			char buffer[64];
			std::snprintf(buffer, sizeof buffer, "%g", value);
			return buffer;
		}

		String serialize(const Object& value)
		{
			switch (value.kind())
			{
			case Object::Kind::Null:
				return "null";
			case Object::Kind::Boolean:
				return value.as_boolean() ? "true" : "false";
			case Object::Kind::Integer:
				return std::to_string(value.as_integer());
			case Object::Kind::Real:
				return format_real(value.as_real());
			case Object::Kind::String:
				return "(" +
					escape_string(static_cast<String>(value.as_string())) + ")";
			case Object::Kind::Name:
				return "/" + escape_name(static_cast<String>(value.as_name()));
			case Object::Kind::Reference:
			{
				const Ref ref = value.as_reference();
				return std::to_string(ref.number) + " " +
					std::to_string(ref.generation) + " R";
			}
			case Object::Kind::Array:
			{
				String out = "[";
				bool first = true;
				for (const Object& item : value.array())
				{
					if (!first) out += ' ';
					first = false;
					out += serialize(item);
				}
				return out + "]";
			}
			case Object::Kind::Dictionary:
			case Object::Kind::Stream:
			{
				String out = "<<";
				bool first = true;
				for (const auto& entry : value.entries())
				{
					if (!first) out += ' ';
					first = false;
					out += "/" + escape_name(static_cast<String>(entry.first)) +
						' ' + serialize(entry.second);
				}
				return out + ">>";
			}
			}
			return "null";
		}
	}

	// ======================================================================
	// Object
	// ======================================================================

	Object::Object() = default;

	Object Object::boolean(bool value)
	{
		Object result;
		result.kind_ = Kind::Boolean;
		result.bool_ = value;
		return result;
	}

	Object Object::integer(long long value)
	{
		Object result;
		result.kind_ = Kind::Integer;
		result.integer_ = value;
		return result;
	}

	Object Object::real(double value)
	{
		Object result;
		result.kind_ = Kind::Real;
		result.real_ = value;
		return result;
	}

	Object Object::string(cppString value)
	{
		Object result;
		result.kind_ = Kind::String;
		result.text_ = std::move(value);
		return result;
	}

	Object Object::name(cppString value)
	{
		Object result;
		result.kind_ = Kind::Name;
		result.text_ = std::move(value);
		return result;
	}

	Object Object::make_array()
	{
		Object result;
		result.kind_ = Kind::Array;
		return result;
	}

	Object Object::dictionary()
	{
		Object result;
		result.kind_ = Kind::Dictionary;
		return result;
	}

	Object Object::stream(Object dict, cppString data)
	{
		Object result;
		result.kind_ = Kind::Stream;
		result.text_ = std::move(data);
		if (dict.kind_ == Kind::Dictionary)
			result.entries_ = std::move(dict.entries_);
		return result;
	}

	Object Object::reference(Ref target)
	{
		Object result;
		result.kind_ = Kind::Reference;
		result.ref_ = target;
		return result;
	}

	Object::Kind Object::kind() const noexcept { return kind_; }
	bool Object::is_null() const noexcept { return kind_ == Kind::Null; }
	bool Object::is_boolean() const noexcept { return kind_ == Kind::Boolean; }
	bool Object::is_integer() const noexcept { return kind_ == Kind::Integer; }
	bool Object::is_real() const noexcept { return kind_ == Kind::Real; }
	bool Object::is_number() const noexcept
	{
		return kind_ == Kind::Integer || kind_ == Kind::Real;
	}
	bool Object::is_string() const noexcept { return kind_ == Kind::String; }
	bool Object::is_name() const noexcept { return kind_ == Kind::Name; }
	bool Object::is_array() const noexcept { return kind_ == Kind::Array; }
	bool Object::is_dictionary() const noexcept
	{
		return kind_ == Kind::Dictionary;
	}
	bool Object::is_stream() const noexcept { return kind_ == Kind::Stream; }
	bool Object::is_reference() const noexcept
	{
		return kind_ == Kind::Reference;
	}

	bool Object::as_boolean() const
	{
		if (kind_ != Kind::Boolean)
			throw Invalid_Operation("pdf: object is not a boolean");
		return bool_;
	}

	long long Object::as_integer() const
	{
		if (kind_ != Kind::Integer)
			throw Invalid_Operation("pdf: object is not an integer");
		return integer_;
	}

	double Object::as_real() const
	{
		if (kind_ == Kind::Real) return real_;
		if (kind_ == Kind::Integer) return static_cast<double>(integer_);
		throw Invalid_Operation("pdf: object is not a number");
	}

	const cppString& Object::as_string() const
	{
		if (kind_ != Kind::String)
			throw Invalid_Operation("pdf: object is not a string");
		return text_;
	}

	const cppString& Object::as_name() const
	{
		if (kind_ != Kind::Name)
			throw Invalid_Operation("pdf: object is not a name");
		return text_;
	}

	Ref Object::as_reference() const
	{
		if (kind_ != Kind::Reference)
			throw Invalid_Operation("pdf: object is not a reference");
		return ref_;
	}

	std::vector<Object>& Object::array()
	{
		if (kind_ != Kind::Array)
			throw Invalid_Operation("pdf: object is not an array");
		return items_;
	}

	const std::vector<Object>& Object::array() const
	{
		if (kind_ != Kind::Array)
			throw Invalid_Operation("pdf: object is not an array");
		return items_;
	}

	Object& Object::at(std::size_t index)
	{
		if (kind_ != Kind::Array || index >= items_.size())
			throw Invalid_Operation("pdf: array index out of range");
		return items_[index];
	}

	const Object& Object::at(std::size_t index) const
	{
		if (kind_ != Kind::Array || index >= items_.size())
			throw Invalid_Operation("pdf: array index out of range");
		return items_[index];
	}

	void Object::push_back(Object value)
	{
		if (kind_ != Kind::Array)
			throw Invalid_Operation("pdf: object is not an array");
		items_.push_back(std::move(value));
	}

	const Object* Object::find(const cppString& key) const
	{
		if (kind_ != Kind::Dictionary && kind_ != Kind::Stream) return nullptr;
		const String needle = norm_key(key);
		for (const auto& entry : entries_)
			if (static_cast<String>(entry.first) == needle) return &entry.second;
		return nullptr;
	}

	Object& Object::operator[](const cppString& key)
	{
		if (kind_ != Kind::Dictionary && kind_ != Kind::Stream)
			throw Invalid_Operation("pdf: object is not a dictionary");
		const String needle = norm_key(key);
		for (auto& entry : entries_)
			if (static_cast<String>(entry.first) == needle) return entry.second;
		entries_.emplace_back(cppString(needle), Object());
		return entries_.back().second;
	}

	bool Object::erase(const cppString& key)
	{
		if (kind_ != Kind::Dictionary && kind_ != Kind::Stream) return false;
		const String needle = norm_key(key);
		for (std::size_t i = 0; i < entries_.size(); ++i)
		{
			if (static_cast<String>(entries_[i].first) == needle)
			{
				entries_.erase(entries_.begin() + static_cast<long long>(i));
				return true;
			}
		}
		return false;
	}

	std::size_t Object::size() const
	{
		if (kind_ == Kind::Array) return items_.size();
		if (kind_ == Kind::Dictionary || kind_ == Kind::Stream)
			return entries_.size();
		return 0;
	}

	bool Object::contains(const cppString& key) const
	{
		return find(key) != nullptr;
	}

	const std::vector<std::pair<cppString, Object>>& Object::entries() const
	{
		if (kind_ != Kind::Dictionary && kind_ != Kind::Stream)
			throw Invalid_Operation("pdf: object is not a dictionary");
		return entries_;
	}

	Object& Object::stream_dict()
	{
		if (kind_ != Kind::Stream)
			throw Invalid_Operation("pdf: object is not a stream");
		return *this; // A stream delegates dictionary access to itself.
	}

	const Object& Object::stream_dict() const
	{
		if (kind_ != Kind::Stream)
			throw Invalid_Operation("pdf: object is not a stream");
		return *this;
	}

	const cppString& Object::stream_data() const
	{
		if (kind_ != Kind::Stream)
			throw Invalid_Operation("pdf: object is not a stream");
		return text_;
	}

	void Object::set_stream_data(cppString data)
	{
		if (kind_ != Kind::Stream)
			throw Invalid_Operation("pdf: object is not a stream");
		text_ = std::move(data);
	}

	// ======================================================================
	// Document internals
	// ======================================================================

	namespace
	{
		struct Xref_Entry
		{
			int type = 0; // 0 free, 1 plain offset, 2 inside object stream
			long long a = -1;
			long long b = 0;
		};
	}

	// The decoded ToUnicode mapping attached to one font.
	struct Document::Font_Cache
	{
		bool has_cmap = false;
		int width = 1;
		std::map<long long, String> table{};
	};

	const Object* Document::resolve(const Ref& ref) const
	{
		if (ref.number <= 0) return nullptr;
		const auto it = objects_.find(ref.number);
		if (it == objects_.end()) return nullptr;
		if (!it->second.in_use) return nullptr;
		return &it->second.value;
	}

	Object* Document::resolve(const Ref& ref)
	{
		return const_cast<Object*>(
			static_cast<const Document*>(this)->resolve(ref));
	}

	const Object* Document::object(int number) const
	{
		return resolve(Ref{ number, 0 });
	}

	Object* Document::object(int number)
	{
		return resolve(Ref{ number, 0 });
	}

	const Object* Document::object(const Ref& ref) const
	{
		return resolve(ref);
	}

	Object* Document::object(const Ref& ref)
	{
		return resolve(ref);
	}

	Ref Document::add_object(Object value)
	{
		const int number = next_number_++;
		Entry entry;
		entry.generation = 0;
		entry.in_use = true;
		entry.value = std::move(value);
		objects_[number] = std::move(entry);
		return Ref{ number, 0 };
	}

	void Document::store_object(int number, int generation, Object value)
	{
		Entry entry;
		entry.generation = generation;
		entry.in_use = true;
		entry.value = std::move(value);
		objects_[number] = std::move(entry);
		if (number >= next_number_)
			next_number_ = number + 1;
	}

	cppString Document::decoded_stream(const Object& stream) const
	{
		const Bytes raw = static_cast<String>(stream.stream_data());
		const Object* filter = stream.stream_dict().find("/Filter");
		if (filter == nullptr || filter->is_null()) return cppString(raw);
		auto flate_name = [](const Object& value)
		{
			return value.is_name() &&
				strip_slash(static_cast<String>(value.as_name())) == "FlateDecode";
		};
		if (filter->is_name())
		{
			require(flate_name(*filter), "pdf: unsupported stream filter");
			return cppString(inflate_bytes(raw));
		}
		if (filter->is_string())
		{
			require(static_cast<String>(filter->as_string()) == "FlateDecode",
				"pdf: unsupported stream filter");
			return cppString(inflate_bytes(raw));
		}
		if (filter->is_array())
		{
			if (filter->array().empty()) return cppString(raw);
			require(filter->array().size() == 1 && flate_name(filter->array()[0]),
				"pdf: unsupported stream filter chain");
			return cppString(inflate_bytes(raw));
		}
		throw Invalid_Format("pdf: unsupported stream filter");
	}

	// Expands an object stream (PDF 1.5 compressed objects) into the map.
	void Document::expand_object_stream(const Object& stream)
	{
		const Object* count = stream.stream_dict().find("/N");
		const Object* first = stream.stream_dict().find("/First");
		require(count != nullptr && count->is_integer() &&
			first != nullptr && first->is_integer(),
			"pdf: malformed object stream");
		const long long objects = count->as_integer();
		const long long first_offset = first->as_integer();
		const Bytes data = static_cast<String>(decoded_stream(stream));
		std::vector<std::pair<int, int>> headers;
		std::size_t at = 0;
		for (long long i = 0; i < objects; ++i)
		{
			skip_white(data, at);
			long long number = 0;
			long long generation = 0;
			require(parse_ll(data, at, number), "pdf: malformed object stream");
			skip_white(data, at);
			require(parse_ll(data, at, generation),
				"pdf: malformed object stream");
			headers.emplace_back(static_cast<int>(number),
				static_cast<int>(generation));
		}
		require(first_offset >= 0 &&
			first_offset <= static_cast<long long>(data.size()),
			"pdf: object stream first offset out of range");
		at = static_cast<std::size_t>(first_offset);
		for (const auto& header : headers)
		{
			skip_white(data, at);
			// Tolerate writers that keep the "obj" keyword anyway.
			(void)match_keyword(data, at, "obj");
			Object value = parse_value(data, at);
			store_object(header.first, header.second, std::move(value));
		}
	}

	Document Document::parse(const cppString& bytes)
	{
		const Bytes data = static_cast<String>(bytes);
		require(data.size() >= 8, "pdf: file too small to be a PDF");
		const std::size_t header = data.find("%PDF-");
		require(header != Bytes::npos && header <= 1024,
			"pdf: %PDF- header not found");

		// The startxref offset sits near the end of the file.
		const std::size_t tail_start =
			data.size() > 2048 ? data.size() - 2048 : 0;
		const std::size_t startxref = data.rfind("startxref");
		require(startxref != Bytes::npos && startxref >= tail_start,
			"pdf: startxref not found");
		std::size_t at = startxref + 9;
		long long xref_offset = -1;
		skip_white(data, at);
		require(parse_ll(data, at, xref_offset) && xref_offset >= 0,
			"pdf: startxref offset missing");

		std::map<int, Xref_Entry> entries;
		Object trailer = Object::dictionary();

		std::size_t cursor = static_cast<std::size_t>(xref_offset);
		skip_white(data, cursor);
		if (match_keyword(data, cursor, "xref"))
		{
			// Classic cross-reference table: one or more sections.
			for (;;)
			{
				skip_white(data, cursor);
				long long start = 0;
				if (!parse_ll(data, cursor, start)) break;
				skip_white(data, cursor);
				long long count = 0;
				require(parse_ll(data, cursor, count),
					"pdf: malformed xref subsection header");
				for (long long i = 0; i < count; ++i)
				{
					skip_white(data, cursor);
					long long offset = 0;
					long long generation = 0;
					require(parse_ll(data, cursor, offset),
						"pdf: malformed xref entry");
					skip_white(data, cursor);
					require(parse_ll(data, cursor, generation),
						"pdf: malformed xref entry");
					skip_white(data, cursor);
					require(cursor < data.size(), "pdf: truncated xref entry");
					const char type = data[cursor++];
					require(type == 'n' || type == 'f',
						"pdf: malformed xref entry type");
					if (type == 'n')
						entries[static_cast<int>(start + i)] =
							Xref_Entry{ 1, offset, generation };
				}
			}
			skip_white(data, cursor);
			require(match_keyword(data, cursor, "trailer"),
				"pdf: trailer keyword expected");
			trailer = parse_value(data, cursor);
			require(trailer.is_dictionary(), "pdf: trailer must be a dictionary");
		}
		else
		{
			// Cross-reference stream (PDF 1.5+).
			Raw_Object raw = parse_object_at(data, xref_offset);
			require(raw.value.is_stream(), "pdf: xref stream expected");
			const Object& dict = raw.value.stream_dict();
			for (const char* key : { "/Root", "/Info", "/Size" })
				if (const Object* value = dict.find(key))
					trailer[cppString(key)] = *value;
			require(!dict.contains("/Encrypt"),
				"pdf: encrypted documents are not supported");

			const Object* widths = dict.find("/W");
			require(widths != nullptr && widths->is_array() &&
				widths->array().size() == 3,
				"pdf: malformed xref stream /W entry");
			long long w[3] = {};
			for (int i = 0; i < 3; ++i)
			{
				const Object& column = widths->array()[static_cast<std::size_t>(i)];
				w[i] = column.is_integer() ? column.as_integer() : 0;
			}
			std::vector<std::pair<long long, long long>> sections;
			if (const Object* index = dict.find("/Index");
				index != nullptr && index->is_array())
			{
				for (std::size_t i = 0; i + 1 < index->array().size(); i += 2)
				{
					const Object& start = index->array()[i];
					const Object& count = index->array()[i + 1];
					require(start.is_integer() && count.is_integer(),
						"pdf: malformed xref stream /Index entry");
					sections.emplace_back(start.as_integer(), count.as_integer());
				}
			}
			else
			{
				const Object* size = dict.find("/Size");
				const long long total =
					size != nullptr && size->is_integer() ? size->as_integer() : 0;
				sections.emplace_back(0, total);
			}

			if (const Object* parms = dict.find("/DecodeParms"))
			{
				const Object* predictor =
					parms->is_dictionary() ? parms->find("/Predictor") : nullptr;
				require(predictor == nullptr || !predictor->is_integer() ||
					predictor->as_integer() <= 1,
					"pdf: xref stream predictors are not supported");
			}

			const Bytes payload =
				dict.contains("/Filter")
					? static_cast<String>(inflate_bytes(
						static_cast<String>(raw.value.stream_data())))
					: static_cast<String>(raw.value.stream_data());

			const long long row_size = w[0] + w[1] + w[2];
			require(row_size > 0, "pdf: xref stream row size is zero");
			std::size_t offset = 0;
			for (const auto& section : sections)
			{
				for (long long i = 0; i < section.second; ++i)
				{
					require(offset + static_cast<std::size_t>(row_size) <=
						payload.size(),
						"pdf: xref stream data truncated");
					std::size_t cell = offset;
					long long column[3] = {};
					for (int c = 0; c < 3; ++c)
					{
						for (long long byte = 0; byte < w[c]; ++byte)
							column[c] = (column[c] << 8) |
								static_cast<unsigned char>(payload[cell++]);
					}
					const long long type = w[0] == 0 ? 1 : column[0];
					const int number =
						static_cast<int>(section.first + i);
					if (type == 1)
						entries[number] = Xref_Entry{ 1, column[1], column[2] };
					else if (type == 2)
						entries[number] = Xref_Entry{ 2, column[1], column[2] };
					offset += static_cast<std::size_t>(row_size);
				}
			}
		}

		require(trailer.contains("/Root"), "pdf: trailer has no /Root entry");
		const Object* root = trailer.find("/Root");
		require(root != nullptr && root->is_reference(),
			"pdf: /Root must be a reference");
		require(!trailer.contains("/Encrypt"),
			"pdf: encrypted documents are not supported");

		Document document;
		document.trailer_ = trailer;

		// Materialize plain objects first, then expand object streams.
		std::vector<int> compressed;
		for (const auto& entry : entries)
			if (entry.second.type == 2)
				compressed.push_back(entry.first);
		for (const auto& entry : entries)
		{
			if (entry.second.type != 1) continue;
			Raw_Object raw = parse_object_at(data, entry.second.a);
			require(raw.number == entry.first,
				"pdf: object number mismatch at xref");
			document.store_object(entry.first, raw.generation,
				std::move(raw.value));
		}
		if (!compressed.empty())
		{
			std::map<int, bool> expanded;
			for (const int number : compressed)
			{
				const Xref_Entry& entry = entries[number];
				if (entry.a <= 0 ||
					expanded.contains(static_cast<int>(entry.a)))
					continue;
				expanded[static_cast<int>(entry.a)] = true;
				const Object* stream = document.resolve(
					Ref{ static_cast<int>(entry.a),
						static_cast<int>(entry.b) });
				require(stream != nullptr && stream->is_stream(),
					"pdf: object stream not found");
				document.expand_object_stream(*stream);
			}
		}

		require(!document.objects_.empty(),
			"pdf: document contains no objects");

		const Object* root_value = document.resolve(root->as_reference());
		require(root_value != nullptr, "pdf: catalog object not found");
		document.catalog_ref_ = root->as_reference();
		if (const Object* info = trailer.find("/Info");
			info != nullptr && info->is_reference())
			document.info_ref_ = info->as_reference();
		if (const Object* pages = root_value->find("/Pages");
			pages != nullptr && pages->is_reference())
			document.pages_ref_ = pages->as_reference();
		return document;
	}

	Document Document::create()
	{
		Document document;
		Object catalog = Object::dictionary();
		catalog["/Type"] = Object::name(cppString("/Catalog"));
		catalog["/Pages"] = Object::reference(Ref{ 2, 0 });
		Object pages = Object::dictionary();
		pages["/Type"] = Object::name(cppString("/Pages"));
		pages["/Kids"] = Object::make_array();
		pages["/Count"] = Object::integer(0);
		document.store_object(1, 0, std::move(catalog));
		document.store_object(2, 0, std::move(pages));
		document.catalog_ref_ = Ref{ 1, 0 };
		document.pages_ref_ = Ref{ 2, 0 };
		document.trailer_ = Object::dictionary();
		document.trailer_["/Root"] = Object::reference(Ref{ 1, 0 });
		document.trailer_["/Size"] = Object::integer(2);
		document.created_ = true;
		return document;
	}

	void Document::collect_pages(const Ref& ref, const Object& node,
		const Object& inherited,
		std::vector<std::pair<Ref, Object>>& out) const
	{
		Object resources = inherited.is_dictionary()
			? Object(inherited)
			: Object::dictionary();
		if (const Object* local = node.find("/Resources");
			local != nullptr && local->is_dictionary())
		{
			for (const auto& entry : local->entries())
				resources[entry.first] = entry.second;
		}
		if (const Object* kids = node.find("/Kids");
			kids != nullptr && kids->is_array())
		{
			for (const Object& kid : kids->array())
			{
				if (!kid.is_reference()) continue;
				const Object* child = resolve(kid.as_reference());
				if (child != nullptr)
					collect_pages(kid.as_reference(), *child, resources, out);
			}
			return;
		}
		// No /Kids: treat the node as a page. Store a copy of the page
		// dictionary whose /Resources carries the inherited entries merged
		// with the page's own resources.
		Object page = node;
		page[cppString("/Resources")] = std::move(resources);
		out.emplace_back(ref, std::move(page));
	}

	std::vector<std::pair<Ref, Object>> Document::pages() const
	{
		std::vector<std::pair<Ref, Object>> out;
		const Object* catalog = resolve(catalog_ref_);
		if (catalog == nullptr) return out;
		const Object* tree_ref = catalog->find("/Pages");
		if (tree_ref == nullptr || !tree_ref->is_reference()) return out;
		const Object* tree = resolve(tree_ref->as_reference());
		if (tree == nullptr) return out;
		collect_pages(tree_ref->as_reference(), *tree, Object(), out);
		return out;
	}

	std::size_t Document::page_count() const
	{
		return pages().size();
	}

	namespace
	{
		// One token of a page content stream.
		struct Token
		{
			enum class Kind { End, Name, Str, Num, Open, Op };
			Kind kind = Kind::End;
			String text{};
			double number = 0.0;
			std::vector<Token> items{};
		};

		Token next_content_token(const Bytes& content, std::size_t& at)
		{
			skip_white(content, at);
			if (at >= content.size()) return Token{};
			const char ch = content[at];
			Token token;
			if (ch == '(')
			{
				token.kind = Token::Kind::Str;
				token.text = parse_literal(content, at);
				return token;
			}
			if (ch == '<')
			{
				if (at + 1 < content.size() && content[at + 1] == '<')
				{
					at += 2;
					token.kind = Token::Kind::Op;
					token.text = "<<";
					return token;
				}
				token.kind = Token::Kind::Str;
				token.text = parse_hex(content, at);
				return token;
			}
			if (ch == '>' && at + 1 < content.size() && content[at + 1] == '>')
			{
				at += 2;
				token.kind = Token::Kind::Op;
				token.text = ">>";
				return token;
			}
			if (ch == '/')
			{
				token.kind = Token::Kind::Name;
				token.text = "/" + parse_name_raw(content, at);
				return token;
			}
			if (ch == '[')
			{
				++at;
				token.kind = Token::Kind::Open;
				for (;;)
				{
					Token inner = next_content_token(content, at);
					if (inner.kind == Token::Kind::End) break;
					if (inner.kind == Token::Kind::Op && inner.text == "]") break;
					token.items.push_back(std::move(inner));
				}
				return token;
			}
			if (ch == ']' || ch == '{' || ch == '}')
			{
				++at;
				token.kind = Token::Kind::Op;
				token.text = Bytes(1, ch);
				return token;
			}
			if (is_digit(ch) || ch == '-' || ch == '+' || ch == '.')
			{
				double number = 0.0;
				if (parse_double_raw(content, at, number))
				{
					token.kind = Token::Kind::Num;
					token.number = number;
					return token;
				}
			}
			const std::size_t start = at;
			while (at < content.size() && is_regular(content[at])) ++at;
			token.kind = Token::Kind::Op;
			token.text = content.substr(start, at - start);
			return token;
		}

		void flush_line(String& line, String& out)
		{
			if (!line.empty())
			{
				out += line;
				out.push_back('\n');
				line.clear();
			}
		}
	}

	// Builds the code -> UTF-8 mapping of a font's ToUnicode CMap.
	Document::Font_Cache Document::build_font(const Object& font) const
	{
		Font_Cache cache;
		const Object* to_unicode = font.find("/ToUnicode");
		if (to_unicode == nullptr) return cache;
		const Object* map_stream = to_unicode->is_reference()
			? resolve(to_unicode->as_reference())
			: to_unicode;
		if (map_stream == nullptr || !map_stream->is_stream()) return cache;
		const Bytes cmap = static_cast<String>(decoded_stream(*map_stream));

		auto read_hex_token = [&cmap](std::size_t& at, Bytes& nibbles) -> bool
		{
			skip_white(cmap, at);
			if (at >= cmap.size() || cmap[at] != '<') return false;
			++at;
			nibbles.clear();
			while (at < cmap.size() && cmap[at] != '>')
			{
				const int value = hex_value(cmap[at]);
				if (value >= 0)
					nibbles.push_back(static_cast<char>(value));
				++at;
			}
			if (at < cmap.size()) ++at; // consume '>'
			return true;
		};

		auto pack_nibbles = [](const Bytes& nibbles)
		{
			Bytes bytes;
			std::size_t i = 0;
			for (; i + 1 < nibbles.size(); i += 2)
				bytes.push_back(static_cast<char>((nibbles[i] << 4) | nibbles[i + 1]));
			if (i < nibbles.size())
				bytes.push_back(static_cast<char>(nibbles[i] << 4));
			return bytes;
		};

		auto code_from = [](const Bytes& bytes)
		{
			long long code = 0;
			for (const char raw : bytes)
				code = (code << 8) | static_cast<unsigned char>(raw);
			return code;
		};

		std::size_t at = 0;
		// bfchar sections: "<src> <dst>" pairs.
		for (std::size_t block = cmap.find("beginbfchar", at);
			block != Bytes::npos;
			block = cmap.find("beginbfchar", at))
		{
			std::size_t cursor = block + 11;
			const std::size_t end = cmap.find("endbfchar", cursor);
			if (end == Bytes::npos) break;
			cache.has_cmap = true;
			while (cursor < end)
			{
				Bytes src;
				Bytes dst;
				if (!read_hex_token(cursor, src)) break;
				if (!read_hex_token(cursor, dst)) break;
				const Bytes src_bytes = pack_nibbles(src);
				const Bytes dst_bytes = pack_nibbles(dst);
				cache.width = std::max(cache.width,
					static_cast<int>(src_bytes.size()));
				cache.table[code_from(src_bytes)] = utf16be_to_utf8(dst_bytes);
			}
			at = end + 9;
		}

		// bfrange sections: "<lo> <hi> <dst>" or "<lo> <hi> [<d1> <d2> ...]".
		at = 0;
		for (std::size_t block = cmap.find("beginbfrange", at);
			block != Bytes::npos;
			block = cmap.find("beginbfrange", at))
		{
			std::size_t cursor = block + 12;
			const std::size_t end = cmap.find("endbfrange", cursor);
			if (end == Bytes::npos) break;
			cache.has_cmap = true;
			while (cursor < end)
			{
				Bytes lo;
				Bytes hi;
				if (!read_hex_token(cursor, lo)) break;
				if (!read_hex_token(cursor, hi)) break;
				const Bytes lo_bytes = pack_nibbles(lo);
				const Bytes hi_bytes = pack_nibbles(hi);
				cache.width = std::max(cache.width,
					static_cast<int>(lo_bytes.size()));
				const long long low = code_from(lo_bytes);
				const long long high = code_from(hi_bytes);
				skip_white(cmap, cursor);
				if (cursor < end && cmap[cursor] == '[')
				{
					++cursor;
					for (long long code = low; code <= high; ++code)
					{
						Bytes dst;
						if (!read_hex_token(cursor, dst)) break;
						cache.table[code] =
							utf16be_to_utf8(pack_nibbles(dst));
					}
					while (cursor < end && cmap[cursor] != ']') ++cursor;
					if (cursor < end) ++cursor;
				}
				else
				{
					Bytes dst;
					if (!read_hex_token(cursor, dst)) break;
					const Bytes dst_bytes = pack_nibbles(dst);
					if (dst_bytes.size() >= 2)
					{
						const long long base =
							(static_cast<unsigned char>(dst_bytes[0]) << 8) |
							static_cast<unsigned char>(dst_bytes[1]);
						for (long long code = low; code <= high; ++code)
						{
							String text;
							append_utf8(text, static_cast<unsigned int>(
								base + (code - low)));
							cache.table[code] = std::move(text);
						}
					}
					else if (!dst_bytes.empty())
					{
						const long long base =
							static_cast<unsigned char>(dst_bytes[0]);
						for (long long code = low; code <= high; ++code)
						{
							String text;
							append_utf8(text, static_cast<unsigned int>(
								base + (code - low)));
							cache.table[code] = std::move(text);
						}
					}
				}
			}
			at = end + 10;
		}
		return cache;
	}

	cppString Document::page_text(std::size_t index) const
	{
		const std::vector<std::pair<Ref, Object>> list = pages();
		arg_require(index < list.size(), "pdf: page index out of range");
		const Object& page = list[index].second;

		// Font map for this page.
		std::map<cppString, Object> fonts;
		if (const Object* resources = page.find("/Resources");
			resources != nullptr)
		{
			if (const Object* font_root = resources->find("/Font"))
			{
				for (const auto& entry : font_root->entries())
				{
					if (entry.second.is_reference())
					{
						if (const Object* resolved =
							resolve(entry.second.as_reference()))
							fonts[entry.first] = *resolved;
					}
					else
						fonts[entry.first] = entry.second;
				}
			}
		}
		std::map<cppString, Document::Font_Cache> cache;

		// Gather content stream bytes.
		Bytes content;
		if (const Object* contents = page.find("/Contents"))
		{
			if (contents->is_reference())
			{
				if (const Object* stream = resolve(contents->as_reference());
					stream != nullptr && stream->is_stream())
					content += static_cast<String>(decoded_stream(*stream));
			}
			else if (contents->is_array())
			{
				for (const Object& item : contents->array())
				{
					if (!item.is_reference()) continue;
					if (const Object* stream = resolve(item.as_reference());
						stream != nullptr && stream->is_stream())
					{
						content += static_cast<String>(decoded_stream(*stream));
						content.push_back('\n');
					}
				}
			}
		}

		// Replay the text operators (Tj / TJ / ' / ").
		String out;
		String line;
		String current_font;
		double last_y = 0.0;
		bool have_y = false;
		std::vector<Token> pending;
		std::size_t at = 0;
		auto decode_bytes = [](const String& bytes,
			const Document::Font_Cache& font)
		{
			const bool bom = bytes.size() >= 2 &&
				static_cast<unsigned char>(bytes[0]) == 0xFE &&
				static_cast<unsigned char>(bytes[1]) == 0xFF;
			if (bom) return utf16be_to_utf8(bytes);
			if (font.has_cmap &&
				bytes.size() % static_cast<std::size_t>(font.width) == 0)
			{
				String decoded;
				for (std::size_t pos = 0; pos < bytes.size();
					pos += static_cast<std::size_t>(font.width))
				{
					long long code = 0;
					for (int i = 0; i < font.width; ++i)
						code = (code << 8) | static_cast<unsigned char>(
							bytes[pos + static_cast<std::size_t>(i)]);
					const auto it = font.table.find(code);
					if (it != font.table.end())
						decoded += it->second;
					else
						decoded.push_back('?');
				}
				return decoded;
			}
			return latin1_to_utf8(bytes);
		};
		auto pick_font = [this, &cache, &fonts](const String& name) ->
			const Document::Font_Cache*
		{
			static Document::Font_Cache empty;
			if (name.empty()) return &empty;
			const auto cached = cache.find(cppString(name));
			if (cached != cache.end()) return &cached->second;
			const auto entry = fonts.find(cppString(name));
			if (entry == fonts.end()) return &empty;
			cache[cppString(name)] = build_font(entry->second);
			return &cache[cppString(name)];
		};
		for (Token token = next_content_token(content, at);
			token.kind != Token::Kind::End;
			token = next_content_token(content, at))
		{
			if (token.kind != Token::Kind::Op)
			{
				pending.push_back(std::move(token));
				continue;
			}
			const String& op = token.text;
			auto last_of_kind = [&pending](Token::Kind kind) -> const String*
			{
				for (auto it = pending.rbegin(); it != pending.rend(); ++it)
					if (it->kind == kind) return &it->text;
				return nullptr;
			};
			if (op == "Tf")
			{
				if (const String* name = last_of_kind(Token::Kind::Name))
					current_font = *name;
			}
			else if (op == "Tj" || op == "'" || op == "\"")
			{
				if (op != "Tj") flush_line(line, out);
				if (const String* text = last_of_kind(Token::Kind::Str))
					line += decode_bytes(*text,
						*pick_font(current_font));
			}
			else if (op == "TJ")
			{
				for (const Token& item : pending)
				{
					if (item.kind != Token::Kind::Open) continue;
					for (const Token& element : item.items)
					{
						if (element.kind != Token::Kind::Str) continue;
						line += decode_bytes(element.text,
							*pick_font(current_font));
					}
				}
			}
			else if (op == "T*")
				flush_line(line, out);
			else if (op == "Td" || op == "TD" || op == "Tm")
			{
				// The y operand is the last pending number (Td/TD:
				// tx ty, Tm: a b c d e f). A move whose y differs from
				// the previous one starts a new line; horizontal moves
				// (per-character positioning, kerning) stay on the
				// current line. ET does not flush: many writers emit
				// one BT/ET text object per glyph on the same baseline.
				double y = 0.0;
				bool seen = false;
				for (auto it = pending.rbegin(); it != pending.rend(); ++it)
					if (it->kind == Token::Kind::Num)
					{
						y = it->number;
						seen = true;
						break;
					}
				if (seen && have_y && y != last_y)
					flush_line(line, out);
				if (seen)
				{
					last_y = y;
					have_y = true;
				}
			}
			pending.clear();
		}
		flush_line(line, out);
		return cppString(std::move(out));
	}

	Object& Document::info()
	{
		if (Object* existing = resolve(info_ref_)) return *existing;
		if (const Object* trailer_info = trailer_.find("/Info");
			trailer_info != nullptr && trailer_info->is_reference())
		{
			info_ref_ = trailer_info->as_reference();
			if (Object* existing = resolve(info_ref_)) return *existing;
		}
		const Ref ref = add_object(Object::dictionary());
		(*resolve(ref))["/Type"] = Object::name(cppString("/Info"));
		info_ref_ = ref;
		trailer_["/Info"] = Object::reference(ref);
		return *resolve(ref);
	}

	const Object* Document::info() const
	{
		return resolve(info_ref_);
	}

	void Document::set_info(const cppString& key, const cppString& value)
	{
		Object& dict = info();
		dict[cppString(norm_key(key))] = Object::string(value);
	}

	cppString Document::info_value(const cppString& key) const
	{
		const Object* dict = resolve(info_ref_);
		if (dict == nullptr) return cppString();
		if (const Object* value = dict->find(cppString(norm_key(key)));
			value != nullptr && value->is_string())
			return value->as_string();
		return cppString();
	}

	Object& Document::catalog()
	{
		Object* existing = resolve(catalog_ref_);
		if (existing == nullptr)
			throw Invalid_Operation("pdf: document has no catalog");
		return *existing;
	}

	const Object* Document::catalog() const
	{
		return resolve(catalog_ref_);
	}

	Ref Document::append_page(const cppString& text)
	{
		Object* tree = resolve(pages_ref_);
		if (tree == nullptr || !tree->is_dictionary())
			throw Invalid_Operation("pdf: document has no page tree");
		Object& kids = (*tree)[cppString("/Kids")];
		if (!kids.is_array())
			throw Invalid_Operation("pdf: page tree has no /Kids array");

		// One shared body font for appended pages.
		if (resolve(body_font_ref_) == nullptr)
		{
			Object font = Object::dictionary();
			font["/Type"] = Object::name(cppString("/Font"));
			font["/Subtype"] = Object::name(cppString("/Type1"));
			font["/BaseFont"] = Object::name(cppString("/Helvetica"));
			font["/Encoding"] = Object::name(cppString("/WinAnsiEncoding"));
			body_font_ref_ = add_object(std::move(font));
		}

		// Build the content stream: one line per '\n'.
		Bytes content = "BT\n/F1 24 Tf\n72 720 Td\n";
		{
			const String body = static_cast<String>(text);
			std::size_t start = 0;
			bool first = true;
			while (start <= body.size())
			{
				const std::size_t end = body.find('\n', start);
				const String piece = end == String::npos
					? body.substr(start)
					: body.substr(start, end - start);
				if (!first) content += "0 -28 Td\n";
				first = false;
				content += "(" + escape_string(piece) + ") Tj\n";
				if (end == String::npos) break;
				start = end + 1;
			}
		}
		content += "ET\n";

		Object stream_dict = Object::dictionary();
		stream_dict["/Length"] = Object::integer(
			static_cast<long long>(content.size()));
		const Ref content_ref = add_object(Object::stream(
			std::move(stream_dict), cppString(content)));

		Object page = Object::dictionary();
		page["/Type"] = Object::name(cppString("/Page"));
		page["/Parent"] = Object::reference(pages_ref_);
		Object media = Object::make_array();
		media.push_back(Object::integer(0));
		media.push_back(Object::integer(0));
		media.push_back(Object::integer(612));
		media.push_back(Object::integer(792));
		page["/MediaBox"] = std::move(media);
		Object resources = Object::dictionary();
		Object font_map = Object::dictionary();
		font_map["/F1"] = Object::reference(body_font_ref_);
		resources["/Font"] = std::move(font_map);
		page["/Resources"] = std::move(resources);
		page["/Contents"] = Object::reference(content_ref);
		const Ref page_ref = add_object(std::move(page));

		kids.push_back(Object::reference(page_ref));
		(*tree)["/Count"] = Object::integer(
			static_cast<long long>(kids.array().size()));
		return page_ref;
	}

	cppString Document::save() const
	{
		const Object* root = trailer_.find("/Root");
		require(root != nullptr && root->is_reference(),
			"pdf: document has no catalog reference");

		String out = "%PDF-1.7\n%\xE2\xE3\xCF\xD3\n";
		std::map<int, std::size_t> offsets;
		for (const auto& item : objects_)
		{
			const int number = item.first;
			const Entry& entry = item.second;
			offsets[number] = out.size();
			out += std::to_string(number) + " " +
				std::to_string(entry.generation) + " obj\n";
			if (entry.value.is_stream())
			{
				Object dict = entry.value; // copy to inject /Length
				dict[cppString("/Length")] = Object::integer(
					static_cast<long long>(entry.value.stream_data().size()));
				out += serialize(dict) + "\nstream\n";
				out += static_cast<String>(entry.value.stream_data());
				out += "\nendstream\n";
			}
			else
				out += serialize(entry.value) + "\n";
			out += "endobj\n";
		}

		const int max_number =
			objects_.empty() ? 0 : objects_.rbegin()->first;
		const std::size_t xref_offset = out.size();
		out += "xref\n0 " + std::to_string(max_number + 1) + "\n";
		{
			char buffer[32];
			std::snprintf(buffer, sizeof buffer, "%010d %05d f\r\n", 0, 65535);
			out += buffer;
		}
		std::size_t expected = 1;
		for (const auto& item : objects_)
		{
			while (expected < static_cast<std::size_t>(item.first))
			{
				char buffer[32];
				std::snprintf(buffer, sizeof buffer, "%010d %05d f\r\n", 0, 0);
				out += buffer;
				++expected;
			}
			char buffer[32];
			std::snprintf(buffer, sizeof buffer, "%010d %05d n\r\n",
				static_cast<int>(offsets[item.first]), item.second.generation);
			out += buffer;
			++expected;
		}

		Object trailer = trailer_;
		trailer["/Size"] = Object::integer(max_number + 1);
		out += "trailer\n" + serialize(trailer) + "\n";
		out += "startxref\n" + std::to_string(xref_offset) + "\n%%EOF\n";
		return cppString(std::move(out));
	}

	cppString inflate(const cppString& packed)
	{
		return cppString(inflate_bytes(static_cast<String>(packed)));
	}
}
