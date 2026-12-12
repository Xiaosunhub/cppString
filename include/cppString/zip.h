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

#ifndef CPPSTRING_ZIP_H_
#define CPPSTRING_ZIP_H_

#include "cppString.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace cppstr::zip {

// =====================================================================
//  zip — minimal ZIP (PKWARE archive) reader and writer with a built-in
//  RFC 1951 inflate, shared by the excel / wpsword / pdf modules.
//
//  * Reading: the central directory is parsed from the end-of-central-
//    directory record; entries are extracted (stored or deflate) with a
//    CRC-32 verification and a decompression-bomb guard.
//  * Writing: stored (uncompressed) entries, UTF-8 name flag set.
//  * Errors throw cppstr::Invalid_Format / Invalid_Argument with a
//    "zip: " prefix; every check is bounds-guarded against hostile data.
// =====================================================================

using Bytes = String;

struct Entry
{
    Bytes name{};
    unsigned method = 0;
    std::uint32_t crc = 0;
    std::size_t compressed_size = 0;
    std::size_t uncompressed_size = 0;
    std::size_t local_offset = 0;
};

// ---- reading ------------------------------------------------------------

// Parses the central directory of an archive held in memory.
std::vector<Entry> entries(const Bytes& data);

// Extracts one entry (stored or deflate, CRC-32 verified).
Bytes read(const Bytes& data, const Entry& entry);

// Convenience: locate an entry by exact name, then extract it. Throws
// Invalid_Format when the archive has no such entry.
Bytes read(const Bytes& data, const Bytes& name);

// ---- decompression ------------------------------------------------------

// Inflates a raw RFC 1951 deflate stream (stored / fixed / dynamic
// Huffman). max_bytes caps the output so a hostile stream cannot make
// inflate allocate unbounded memory; SIZE_MAX disables the cap.
Bytes inflate(const Bytes& input, std::size_t max_bytes = SIZE_MAX);

// Same as inflate but transparently strips an RFC 1950 (zlib) wrapper
// when the first two bytes form a valid zlib header; raw deflate input
// is accepted as-is (this is what PDF content streams need).
Bytes inflate_zlib(const Bytes& input, std::size_t max_bytes = SIZE_MAX);

// ---- writing (stored entries) -------------------------------------------

// Appends one stored entry and its central-directory record.
void write_entry(Bytes& out, const Bytes& name, const Bytes& payload,
    std::vector<Bytes>& central);

// Appends the central directory + end record and returns the archive.
Bytes finish(Bytes out, const std::vector<Bytes>& central);

} // namespace cppstr::zip

#endif // CPPSTRING_ZIP_H_
