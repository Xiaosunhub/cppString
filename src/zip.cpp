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

#include "zip.h"
#include "checksum.h"

#include <algorithm>
#include <array>

namespace cppstr::zip {

namespace
{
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
			throw Invalid_Format("zip: truncated ZIP structure");

		return static_cast<std::uint16_t>(
			static_cast<unsigned char>(data[at])) |
			static_cast<std::uint16_t>(
			static_cast<unsigned char>(data[at + 1])) << 8;
	}

	std::uint32_t get32(const Bytes& data, std::size_t at)
	{
		if (at + 4 > data.size())
			throw Invalid_Format("zip: truncated ZIP structure");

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

	class Bit_Reader
	{
		const unsigned char* m_data = nullptr;
		std::size_t m_size = 0;
		std::size_t m_pos = 0;
		unsigned m_bits = 0;
		int m_count = 0;

	public:
		Bit_Reader(const Bytes& data)
			: m_data(reinterpret_cast<const unsigned char*>(data.data())),
			  m_size(data.size())
		{
		}

		unsigned read(int count)
		{
			while (m_count < count)
			{
				require(m_pos < m_size, "zip: truncated deflate stream");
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
				require(lengths[i] <= 15, "zip: bad Huffman length");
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

		int decode(Bit_Reader& reader) const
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

			throw Invalid_Format("zip: invalid Huffman code");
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
}

Bytes inflate(const Bytes& input, std::size_t max_bytes)
{
	Bit_Reader reader(input);
	Bytes out;
	bool last_block = false;

	// Cap the output so a hostile archive cannot make inflate
	// allocate unbounded memory (decompression-bomb guard).
	const auto append = [&out, max_bytes](char ch)
	{
		require(out.size() < max_bytes,
			"zip: decompressed data exceeds the entry size");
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
			require((len ^ 0xffffu) == nlen, "zip: bad stored block length");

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
						require(!lengths.empty(), "zip: bad repeat code");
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
					"zip: overlong Huffman table");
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

				require(symbol < 286, "zip: invalid length symbol");
				const std::size_t li = static_cast<std::size_t>(symbol - 257);
				const int length = LENGTH_BASE[li] +
					static_cast<int>(reader.read(
						static_cast<int>(LENGTH_EXTRA[li])));

				const int dsymbol = distances.decode(reader);
				require(dsymbol < 30, "zip: invalid distance symbol");
				const std::size_t di = static_cast<std::size_t>(dsymbol);
				const int distance = DIST_BASE[di] +
					static_cast<int>(reader.read(
						static_cast<int>(DIST_EXTRA[di])));

				require(distance > 0 &&
					static_cast<std::size_t>(distance) <= out.size(),
					"zip: deflate distance out of range");

				for (int i = 0; i < length; ++i)
					append(out[out.size() - static_cast<std::size_t>(distance)]);
			}
		}
		else
		{
			throw Invalid_Format("zip: unsupported deflate block type");
		}
	} while (!last_block);

	return out;
}

Bytes inflate_zlib(const Bytes& input, std::size_t max_bytes)
{
	// RFC 1950 zlib wrapper: CMF/FLG, CM == 8 (deflate) and the header
	// checksum (CMF*256 + FLG) divisible by 31. Everything else is
	// treated as a raw deflate stream.
	if (input.size() >= 2)
	{
		const unsigned cmf = static_cast<unsigned char>(input[0]);
		const unsigned flg = static_cast<unsigned char>(input[1]);
		if ((cmf & 0x0F) == 8 && ((cmf << 8) | flg) % 31 == 0)
			return inflate(input.substr(2), max_bytes);
	}
	return inflate(input, max_bytes);
}

std::vector<Entry> entries(const Bytes& data)
{
	require(data.size() >= 22, "zip: not a ZIP archive");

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
	require(eocd != Bytes::npos, "zip: ZIP end record not found");

	const std::size_t count = get16(data, eocd + 10);
	std::size_t at = get32(data, eocd + 16);

	std::vector<Entry> result;
	result.reserve(count);

	for (std::size_t i = 0; i < count; ++i)
	{
		require(get32(data, at) == 0x02014b50u,
			"zip: bad ZIP central directory");
		Entry entry;
		entry.method = get16(data, at + 10);
		entry.crc = get32(data, at + 16);
		entry.compressed_size = get32(data, at + 20);
		entry.uncompressed_size = get32(data, at + 24);
		const std::size_t name_length = get16(data, at + 28);
		const std::size_t extra_length = get16(data, at + 30);
		const std::size_t comment_length = get16(data, at + 32);
		entry.local_offset = get32(data, at + 42);
		require(at + 46 + name_length + extra_length + comment_length <= data.size(),
			"zip: truncated ZIP central directory");

		entry.name = data.substr(at + 46, name_length);
		result.push_back(std::move(entry));
		at += 46 + name_length + extra_length + comment_length;
	}

	return result;
}

Bytes read(const Bytes& data, const Entry& entry)
{
	require(get32(data, entry.local_offset) == 0x04034b50u,
		"zip: bad ZIP local header");
	const std::size_t name_length = get16(data, entry.local_offset + 26);
	const std::size_t extra_length = get16(data, entry.local_offset + 28);
	const std::size_t start = entry.local_offset + 30 +
		name_length + extra_length;
	require(start + entry.compressed_size <= data.size(),
		"zip: truncated ZIP entry");
	// The central directory and the local header must agree on the
	// entry name; otherwise an attacker could make read-by-entry
	// return data belonging to a different file.
	require(data.substr(entry.local_offset + 30, name_length) == entry.name,
		"zip: ZIP local header name mismatch");

	const Bytes raw = data.substr(start, entry.compressed_size);

	Bytes result;
	if (entry.method == 0)
		result = raw;
	else if (entry.method == 8)
	{
		result = inflate(raw, entry.uncompressed_size);
		require(result.size() == entry.uncompressed_size,
			"zip: deflate size mismatch");
	}
	else
		throw Invalid_Format("zip: unsupported ZIP compression method");

	// Verify the recorded CRC-32 so corrupt entries fail loudly
	// instead of silently returning damaged content.
	require(checksum::crc32(cppString(result)) == entry.crc,
		"zip: ZIP entry CRC mismatch");
	return result;
}

Bytes read(const Bytes& data, const Bytes& name)
{
	for (const Entry& entry : entries(data))
	{
		if (entry.name == name)
			return read(data, entry);
	}
	throw Invalid_Format("zip: no such ZIP entry");
}

void write_entry(Bytes& out, const Bytes& name, const Bytes& payload,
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

Bytes finish(Bytes out, const std::vector<Bytes>& central)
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

} // namespace cppstr::zip
