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
// OUT OF IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#ifndef CPPSTRING_TRANSLATE_H_
#define CPPSTRING_TRANSLATE_H_

#include "cppString.h"

#include <cstddef>
#include <functional>
#include <vector>

// translate - an offline, dictionary-driven text translator.
//
// The built-in dictionary covers everyday Chinese <-> English words and
// phrases; the reverse direction is generated from the same data so the two
// directions stay in sync. Other language pairs work through a user supplied
// Dictionary, and an optional backend callback can delegate to an online
// service. No network access happens inside this module, which keeps it safe
// for offline builds and deterministic tests.
//
// Example:
//   cppstr::translate::Translator tr;
//   String s = static_cast<String>(tr.to_english("你好，世界！"));  // Hello, world!

namespace cppstr::translate
{
	enum class Language
	{
		Auto,
		Chinese,
		English,
		Japanese,
		Korean,
		French,
		German,
		Spanish
	};

	// Short stable name ("zh", "en", "ja", "ko", "fr", "de", "es", "auto").
	CPPSTRING_EXPORT cppString language_code(Language language);
	CPPSTRING_EXPORT Language language_from_code(const cppString& code);
	CPPSTRING_EXPORT cppString language_name(Language language);

	// Script-based guess: CJK ideographs -> Chinese, kana -> Japanese,
	// hangul -> Korean, otherwise English. Auto and unknown codes are
	// never returned.
	CPPSTRING_EXPORT Language detect(const cppString& text);

	struct CPPSTRING_EXPORT Entry
	{
		cppString source{};
		cppString target{};
		Language from = Language::Auto;
		Language to = Language::Auto;
	};

	class CPPSTRING_EXPORT Dictionary
	{
		std::vector<Entry> m_entries{};

	public:
		Dictionary() = default;

		// Returns false for empty source/target or Auto on either side.
		bool add(cppString source, cppString target,
			Language from, Language to);
		bool remove(const cppString& source, Language from, Language to);

		[[nodiscard]] const cppString* lookup(const cppString& source,
			Language from, Language to) const;
		[[nodiscard]] bool contains(const cppString& source,
			Language from, Language to) const;
		[[nodiscard]] std::size_t size() const noexcept { return m_entries.size(); }
		void clear() noexcept { m_entries.clear(); }

		[[nodiscard]] std::vector<Entry> entries(Language from,
			Language to) const;

		// One entry per line: source<TAB>target[<TAB>from<TAB>to].
		// Language columns accept short codes; missing columns mean zh/en.
		// Blank lines and comments starting with '#' are ignored.
		// Returns false if at least one non-blank line is malformed.
		bool load_tsv(const cppString& text);
		[[nodiscard]] cppString dump_tsv() const;
	};

	// Immutable factory dictionary with the built-in Chinese/English data.
	CPPSTRING_EXPORT const Dictionary& builtin_dictionary();

	class CPPSTRING_EXPORT Translator
	{
		const Dictionary* m_custom = nullptr;
		std::function<cppString(const cppString&, Language, Language)> m_backend{};

	public:
		Translator() = default;
		explicit Translator(const Dictionary* custom) noexcept : m_custom(custom) {}

		// The dictionary pointer must outlive the translator. nullptr means
		// only the built-in dictionary is used.
		void set_dictionary(const Dictionary* custom) noexcept { m_custom = custom; }
		[[nodiscard]] const Dictionary* dictionary() const noexcept { return m_custom; }

		// Called before dictionary lookup. An empty result falls back to the
		// dictionary, so a partial online service still benefits from it.
		void set_backend(std::function<cppString(const cppString&, Language, Language)> backend);
		[[nodiscard]] bool has_backend() const noexcept { return static_cast<bool>(m_backend); }

		// Auto resolves the missing side: zh -> en and en -> zh by default.
		// Identical source/target languages return the input unchanged.
		[[nodiscard]] cppString translate(const cppString& text,
			Language from = Language::Auto, Language to = Language::English) const;
		[[nodiscard]] cppString to_english(const cppString& text,
			Language from = Language::Auto) const;
		[[nodiscard]] cppString to_chinese(const cppString& text,
			Language from = Language::Auto) const;
	};

	// Convenience wrappers around the built-in dictionary.
	CPPSTRING_EXPORT cppString translate(const cppString& text,
		Language from, Language to);
	CPPSTRING_EXPORT cppString to_english(const cppString& text,
		Language from = Language::Auto);
	CPPSTRING_EXPORT cppString to_chinese(const cppString& text,
		Language from = Language::Auto);
}

#endif
