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

#ifndef CESL_CODING_H_
#define CESL_CODING_H_

#include "cppString.h"

namespace CESL
{
	namespace coding
	{
		// Base64: standard alphabet with '=' padding.
		String toBase64(const String& data);
		String fromBase64(const String& text);   // throws Invalid_Conversion

		// URL- and filename-safe Base64 (RFC 4648 section 5): alphabet uses
		// '-' and '_' instead of '+' and '/', and no '=' padding is emitted.
		// fromBase64Url also accepts missing padding.
		String toBase64Url(const String& data);
		String fromBase64Url(const String& text); // throws Invalid_Conversion

		// Hex: two characters per byte, optional uppercase output.
		String toHex(const String& data, bool uppercase = false);
		String fromHex(const String& text);      // throws Invalid_Conversion

		// URL percent-encoding: unreserved characters (A-Z a-z 0-9 - _ . ~) are kept,
		// everything else becomes %XX (uppercase hex).
		String urlEncode(const String& data);
		String urlDecode(const String& text);    // accepts %XX and '+', throws Invalid_Conversion

		// Binary: 8 bits per byte, MSB first. fromBinary throws Invalid_Conversion
		// when the length is not a multiple of 8 or contains characters other than 0/1.
		String toBinary(const String& data);
		String fromBinary(const String& text);
		bool is_binary(const String& text) noexcept;

		// Octal: 3 octal digits per byte. fromOctal throws Invalid_Conversion
		// when the length is not a multiple of 3 or contains digits outside 0-7.
		String toOctal(const String& data);
		String fromOctal(const String& text);
		bool is_octal(const String& text) noexcept;

		// General integer radix (base 2-36, digits 0-9 then a-z).
		// toBase throws Invalid_Argument when base is out of range.
		// fromBase accepts an optional leading '-' and is case-insensitive;
		// throws Invalid_Conversion on bad digits or overflow.
		String toBase(unsigned long long value, unsigned base);
		long long fromBase(const String& text, unsigned base);

		// Base32 (RFC 4648 section 6): alphabet A-Z 2-7 with '=' padding.
		// fromBase32 accepts lowercase input and missing padding;
		// throws Invalid_Conversion on characters outside the alphabet.
		String toBase32(const String& data);
		String fromBase32(const String& text);

		// Base58 (Bitcoin alphabet, no 0/O/I/l): each leading zero byte
		// becomes one '1'. fromBase58 throws Invalid_Conversion on
		// characters outside the alphabet.
		String toBase58(const String& data);
		String fromBase58(const String& text);

		// ---- classical ciphers ----

		// ROT13: self-inverse letter substitution.
		String rot13(const String& text);

		// Caesar cipher: shifts ASCII letters by shift (any sign, wraps mod 26);
		// every other byte is left untouched.
		String caesar(const String& text, int shift);

		// ---- Morse code ----

		// Letters and digits become dot/dash groups separated by single spaces,
		// word boundaries become " / ". Throws Invalid_Conversion on characters
		// without a Morse equivalent.
		String toMorse(const String& text);

		// Inverse of toMorse; accepts single spaces between letters and
		// "/" (optionally surrounded by spaces) between words.
		// Throws Invalid_Conversion on unknown groups.
		String fromMorse(const String& text);
	}
}

#endif
