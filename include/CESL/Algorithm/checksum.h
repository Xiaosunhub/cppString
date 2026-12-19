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

#ifndef CESL_CHECKSUM_H_
#define CESL_CHECKSUM_H_

#include "cppString.h"
#include <cstdint>

namespace CESL
{
	// Non-cryptographic checksums for integrity checks and cache keys.
	// None of these is a substitute for a cryptographic hash.
	namespace checksum
	{
		// CRC-32/ISO-HDLC (the zlib / PNG variant).
		std::uint32_t crc32(const String& data) noexcept;
		String crc32_hex(const String& data);          // 8 lowercase hex digits

		// FNV-1a, 64-bit.
		std::uint64_t fnv1a64(const String& data) noexcept;
		String fnv1a64_hex(const String& data);        // 16 lowercase hex digits

		// Adler-32 (the zlib rolling checksum).
		std::uint32_t adler32(const String& data) noexcept;
		String adler32_hex(const String& data);        // 8 lowercase hex digits

		// MD5 (RFC 1321). Legacy digest: fine for cache keys and
		// fingerprints, NOT collision-resistant - never use for security.
		String md5(const String& data);                // 16 raw digest bytes
		String md5_hex(const String& data);            // 32 lowercase hex digits

		// SHA-256 (FIPS 180-4). Collision-resistant digest suitable for
		// integrity checks and content addressing.
		String sha256(const String& data);             // 32 raw digest bytes
		String sha256_hex(const String& data);         // 64 lowercase hex digits

		// HMAC-SHA-256 (RFC 2104). Keys longer than the 64-byte block size
		// are hashed first; short keys are zero-padded.
		String hmac_sha256(const String& key, const String& message);
		String hmac_sha256_hex(const String& key, const String& message);
	}
}

#endif
