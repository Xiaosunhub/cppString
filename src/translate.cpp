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

#include "translate.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <string>
#include <utility>

namespace cppstr::translate
{
	namespace
	{
		using Bytes = std::string;

		struct Pair
		{
			const char* chinese;
			const char* english;
		};

		// Hand-written everyday vocabulary. The reverse direction is derived
		// from this table rather than maintained twice.
		constexpr Pair kPairs[] = {
			{"早上好", "good morning"},
			{"晚上好", "good evening"},
			{"下午好", "good afternoon"},
			{"非常感谢", "thank you very much"},
			{"人工智能", "artificial intelligence"},
			{"机器学习", "machine learning"},
			{"你好", "hello"},
			{"您好", "hi"},
			{"谢谢", "thank you"},
			{"不客气", "you are welcome"},
			{"对不起", "sorry"},
			{"没关系", "never mind"},
			{"再见", "goodbye"},
			{"是的", "yes"},
			{"不是", "no"},
			{"好的", "OK"},
			{"请", "please"},
			{"我们", "we"},
			{"你们", "you"},
			{"他们", "they"},
			{"我的", "my"},
			{"你的", "your"},
			{"喜欢", "like"},
			{"想要", "want"},
			{"需要", "need"},
			{"可以", "can"},
			{"学习", "learn"},
			{"工作", "work"},
			{"电脑", "computer"},
			{"手机", "phone"},
			{"软件", "software"},
			{"硬件", "hardware"},
			{"程序", "program"},
			{"代码", "code"},
			{"字符串", "string"},
			{"文件", "file"},
			{"网络", "network"},
			{"翻译器", "translator"},
			{"翻译", "translation"},
			{"语言", "language"},
			{"中文", "Chinese"},
			{"英文", "English"},
			{"英语", "English"},
			{"世界", "world"},
			{"中国", "China"},
			{"北京", "Beijing"},
			{"今天", "today"},
			{"明天", "tomorrow"},
			{"昨天", "yesterday"},
			{"现在", "now"},
			{"时间", "time"},
			{"朋友", "friend"},
			{"家庭", "family"},
			{"学校", "school"},
			{"公司", "company"},
			{"老师", "teacher"},
			{"学生", "student"},
			{"医生", "doctor"},
			{"水", "water"},
			{"书", "book"},
			{"食物", "food"},
			{"我", "I"},
			{"你", "you"},
			{"您", "you"},
			{"他", "he"},
			{"她", "she"},
			{"它", "it"},
			{"是", "is"},
			{"在", "at"},
			{"有", "have"},
			{"爱", "love"},
			{"会", "can"},
			{"去", "go"},
			{"来", "come"},
			{"吃", "eat"},
			{"喝", "drink"},
			{"看", "see"},
			{"说", "say"},
			{"读", "read"},
			{"写", "write"},
			{"听", "listen"},
			{"零", "zero"},
			{"一", "one"},
			{"二", "two"},
			{"三", "three"},
			{"四", "four"},
			{"五", "five"},
			{"六", "six"},
			{"七", "seven"},
			{"八", "eight"},
			{"九", "nine"},
			{"十", "ten"},
			{"，", ","},
			{"。", "."},
			{"！", "!"},
			{"？", "?"},
			{"：", ":"},
			{"；", ";"},
			{"、", ","},
			{"（", "("},
			{"）", ")"},
			{"“", "\""},
			{"”", "\""},
			{"‘", "'"},
			{"’", "'"},
			{"…", "..."}
		};

		bool is_ascii_word_byte(unsigned char ch)
		{
			return std::isalnum(ch) != 0 || ch == '_';
		}

		bool is_ascii_space(char ch)
		{
			return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' ||
				ch == '\f' || ch == '\v';
		}

		bool is_ascii_open(char ch)
		{
			return ch == '(' || ch == '[' || ch == '{' || ch == '<';
		}

		Bytes trim(const Bytes& text)
		{
			const auto first = text.find_first_not_of(" \t\r\n");
			if (first == Bytes::npos) return Bytes{};
			const auto last = text.find_last_not_of(" \t\r\n");
			return text.substr(first, last - first + 1);
		}

		bool is_cjk_punctuation(const Bytes& s, std::size_t at)
		{
			// U+3000-U+303F (CJK symbols), U+FF00-U+FFEF (fullwidth forms).
			if (at + 2 >= s.size()) return false;
			const unsigned char a = static_cast<unsigned char>(s[at]);
			const unsigned char b = static_cast<unsigned char>(s[at + 1]);
			if (a == 0xe3 && b >= 0x80 && b <= 0x8f) return true;
			if (a == 0xef && b >= 0xbc && b <= 0xbf) return true;
			return false;
		}

		// Start of the next UTF-8 code point (best effort, no exceptions).
		std::size_t next_codepoint(const Bytes& s, std::size_t at)
		{
			if (at >= s.size()) return at;
			const unsigned char lead = static_cast<unsigned char>(s[at]);
			std::size_t width = 1;
			if (lead >= 0xf0) width = 4;
			else if (lead >= 0xe0) width = 3;
			else if (lead >= 0xc0) width = 2;
			if (at + width > s.size()) return at + 1;
			for (std::size_t i = 1; i < width; ++i)
			{
				const unsigned char cont = static_cast<unsigned char>(s[at + i]);
				if ((cont & 0xc0) != 0x80) return at + 1;
			}
			return at + width;
		}

		std::uint32_t codepoint_at(const Bytes& s, std::size_t at)
		{
			const unsigned char lead = static_cast<unsigned char>(s[at]);
			if (lead < 0x80) return lead;
			const std::size_t end = next_codepoint(s, at);
			std::uint32_t cp = 0;
			if (lead < 0xe0) cp = lead & 0x1f;
			else if (lead < 0xf0) cp = lead & 0x0f;
			else cp = lead & 0x07;
			for (std::size_t i = at + 1; i < end; ++i)
				cp = (cp << 6) | (static_cast<unsigned char>(s[i]) & 0x3f);
			return cp;
		}

		enum class Kind
		{
			None,
			Space,
			Open,
			Close,
			Join,
			Word,
			CjkWord,
			CjkPunct
		};

		Kind classify(const Bytes& s, std::size_t at)
		{
			const unsigned char lead = static_cast<unsigned char>(s[at]);
			if (lead < 0x80)
			{
			if (is_ascii_space(static_cast<char>(lead))) return Kind::Space;
			if (is_ascii_open(static_cast<char>(lead))) return Kind::Open;
			if (is_ascii_word_byte(lead)) return Kind::Word;
			// Inline punctuation must not invent spaces between the parts it
			// joins ("a/b" must not become "a / b").
			if (static_cast<char>(lead) == '.' ||
				static_cast<char>(lead) == ',' ||
				static_cast<char>(lead) == ':' ||
				static_cast<char>(lead) == ';' ||
				static_cast<char>(lead) == '\'' ||
				static_cast<char>(lead) == '/')
				return Kind::Join;
			return Kind::Close;
			}
			return is_cjk_punctuation(s, at) ? Kind::CjkPunct : Kind::CjkWord;
		}

		Kind classify_end(const Bytes& s)
		{
			if (s.empty()) return Kind::None;
			std::size_t at = s.size() - 1;
			while (at > 0 && (static_cast<unsigned char>(s[at]) & 0xc0) == 0x80)
				--at;
			return classify(s, at);
		}

		bool needs_space(Kind previous, Kind next)
		{
			if (previous == Kind::None || previous == Kind::Space ||
				previous == Kind::Open || next == Kind::Space ||
				next == Kind::Close || next == Kind::Open ||
				next == Kind::Join || previous == Kind::CjkPunct ||
				next == Kind::CjkPunct)
				return false;
			if (previous == Kind::CjkWord && next == Kind::CjkWord)
				return false;
			return true;
		}

		void append_piece(Bytes& out, Kind& previous, const Bytes& piece)
		{
			if (piece.empty()) return;
			const Kind next = classify(piece, 0);
			if (needs_space(previous, next)) out.push_back(' ');
			out += piece;
			previous = classify_end(piece);
		}

		bool equal_fold(unsigned char a, unsigned char b)
		{
			return std::tolower(a) == std::tolower(b);
		}

		bool has_ascii_letter(const Bytes& s)
		{
			for (unsigned char ch : s)
				if (std::isalpha(ch) != 0) return true;
			return false;
		}

		bool match_at(const Bytes& text, std::size_t at, const Bytes& key,
			bool fold)
		{
			if (key.empty() || at + key.size() > text.size()) return false;
			for (std::size_t i = 0; i < key.size(); ++i)
			{
				const unsigned char a = static_cast<unsigned char>(text[at + i]);
				const unsigned char b = static_cast<unsigned char>(key[i]);
				if (fold ? !equal_fold(a, b) : a != b) return false;
			}
			// Latin words need both boundaries, otherwise "i" would match
			// inside "idea" and "he" inside "hello".
			const bool starts_word = is_ascii_word_byte(
				static_cast<unsigned char>(key.front()));
			const bool ends_word = is_ascii_word_byte(
				static_cast<unsigned char>(key.back()));
			if (starts_word && at > 0 && is_ascii_word_byte(
				static_cast<unsigned char>(text[at - 1]))) return false;
			if (ends_word && at + key.size() < text.size() && is_ascii_word_byte(
				static_cast<unsigned char>(text[at + key.size()]))) return false;
			return true;
		}

		void capitalize_first(Bytes& text)
		{
			if (!text.empty() && std::isalpha(static_cast<unsigned char>(text[0])))
				text[0] = static_cast<char>(std::toupper(
					static_cast<unsigned char>(text[0])));
		}

		Language counterpart(Language language)
		{
			// English is the pivot for every non-Chinese script. Returning
			// Chinese for e.g. Japanese made Auto->Auto a no-op.
			return language == Language::English ? Language::Chinese :
				Language::English;
		}

		bool is_latin(Language language)
		{
			return language == Language::English || language == Language::French ||
				language == Language::German || language == Language::Spanish;
		}

		Dictionary make_builtin()
		{
			Dictionary result;
			for (const Pair& pair : kPairs)
				result.add(cppString(pair.chinese), cppString(pair.english),
					Language::Chinese, Language::English);
			for (const Pair& pair : kPairs)
			{
				if (!result.contains(cppString(pair.english), Language::English,
					Language::Chinese))
					result.add(cppString(pair.english), cppString(pair.chinese),
						Language::English, Language::Chinese);
			}
			return result;
		}
	}

	cppString language_code(Language language)
	{
		switch (language)
		{
		case Language::Auto: return cppString("auto");
		case Language::Chinese: return cppString("zh");
		case Language::English: return cppString("en");
		case Language::Japanese: return cppString("ja");
		case Language::Korean: return cppString("ko");
		case Language::French: return cppString("fr");
		case Language::German: return cppString("de");
		case Language::Spanish: return cppString("es");
		}
		return cppString("auto");
	}

	Language language_from_code(const cppString& code)
	{
		const Bytes text = static_cast<String>(code);
		if (text == "zh" || text == "cn" || text == "chinese") return Language::Chinese;
		if (text == "en" || text == "english") return Language::English;
		if (text == "ja" || text == "jp" || text == "japanese") return Language::Japanese;
		if (text == "ko" || text == "kr" || text == "korean") return Language::Korean;
		if (text == "fr" || text == "french") return Language::French;
		if (text == "de" || text == "german") return Language::German;
		if (text == "es" || text == "spanish") return Language::Spanish;
		return Language::Auto;
	}

	cppString language_name(Language language)
	{
		switch (language)
		{
		case Language::Auto: return cppString("auto");
		case Language::Chinese: return cppString("Chinese");
		case Language::English: return cppString("English");
		case Language::Japanese: return cppString("Japanese");
		case Language::Korean: return cppString("Korean");
		case Language::French: return cppString("French");
		case Language::German: return cppString("German");
		case Language::Spanish: return cppString("Spanish");
		}
		return cppString("auto");
	}

	Language detect(const cppString& text)
	{
		const Bytes bytes = static_cast<String>(text);
		for (std::size_t at = 0; at < bytes.size();)
		{
			const std::uint32_t cp = codepoint_at(bytes, at);
			at = next_codepoint(bytes, at);
			if (cp >= 0x3040 && cp <= 0x30ff) return Language::Japanese;
			if (cp >= 0xac00 && cp <= 0xd7af) return Language::Korean;
			if (cp >= 0x3400 && cp <= 0x9fff) return Language::Chinese;
			if (cp >= 0xf900 && cp <= 0xfaff) return Language::Chinese;
		}
		return Language::English;
	}

	bool Dictionary::add(cppString source, cppString target,
		Language from, Language to)
	{
		const Bytes source_text = static_cast<String>(source);
		const Bytes target_text = static_cast<String>(target);
		// TSV dump/load must stay lossless, so entries cannot contain the
		// field or record separators.
		const auto has_separator = [](const Bytes& value)
		{
			return value.find_first_of("\t\r\n") != Bytes::npos;
		};
		if (source_text.empty() || target_text.empty() ||
			has_separator(source_text) || has_separator(target_text) ||
			from == Language::Auto || to == Language::Auto)
			return false;
		Entry entry;
		entry.source = std::move(source);
		entry.target = std::move(target);
		entry.from = from;
		entry.to = to;
		m_entries.push_back(std::move(entry));
		return true;
	}

	bool Dictionary::remove(const cppString& source, Language from, Language to)
	{
		const auto before = m_entries.size();
		m_entries.erase(std::remove_if(m_entries.begin(), m_entries.end(),
			[&](const Entry& entry)
			{
				return entry.from == from && entry.to == to &&
					entry.source == source;
			}), m_entries.end());
		return m_entries.size() != before;
	}

	const cppString* Dictionary::lookup(const cppString& source,
		Language from, Language to) const
	{
		for (const Entry& entry : m_entries)
		{
			if (entry.from == from && entry.to == to && entry.source == source)
				return &entry.target;
		}
		return nullptr;
	}

	bool Dictionary::contains(const cppString& source,
		Language from, Language to) const
	{
		return lookup(source, from, to) != nullptr;
	}

	std::vector<Entry> Dictionary::entries(Language from, Language to) const
	{
		std::vector<Entry> result;
		for (const Entry& entry : m_entries)
		{
			if ((entry.from == from || entry.from == Language::Auto) &&
				(entry.to == to || entry.to == Language::Auto))
				result.push_back(entry);
		}
		std::stable_sort(result.begin(), result.end(), [](const Entry& a,
			const Entry& b)
		{
			return static_cast<String>(a.source).size() >
				static_cast<String>(b.source).size();
		});
		return result;
	}

	bool Dictionary::load_tsv(const cppString& text)
	{
		bool ok = true;
		const Bytes raw = static_cast<String>(text);
		std::size_t start = 0;
		while (start <= raw.size())
		{
			const std::size_t end = raw.find('\n', start);
			Bytes line = raw.substr(start,
				end == Bytes::npos ? Bytes::npos : end - start);
			start = end == Bytes::npos ? raw.size() + 1 : end + 1;
			if (!line.empty() && line.back() == '\r') line.pop_back();
			if (line.empty() || line[0] == '#') continue;

			Bytes fields[4];
			std::size_t count = 0;
			std::size_t field_start = 0;
			while (count < 4)
			{
				const std::size_t tab = line.find('\t', field_start);
				fields[count++] = trim(line.substr(field_start,
					tab == Bytes::npos ? Bytes::npos : tab - field_start));
				if (tab == Bytes::npos) break;
				field_start = tab + 1;
			}
			const Language from = count >= 3 ?
				language_from_code(cppString(fields[2])) : Language::Chinese;
			const Language to = count >= 4 ?
				language_from_code(cppString(fields[3])) : Language::English;
			if (count < 2 || fields[0].empty() || fields[1].empty() ||
				from == Language::Auto || to == Language::Auto ||
				!add(cppString(fields[0]), cppString(fields[1]), from, to))
				ok = false;
		}
		return ok;
	}

	cppString Dictionary::dump_tsv() const
	{
		Bytes out;
		for (const Entry& entry : m_entries)
		{
			out += static_cast<String>(entry.source);
			out.push_back('\t');
			out += static_cast<String>(entry.target);
			out.push_back('\t');
			out += static_cast<String>(language_code(entry.from));
			out.push_back('\t');
			out += static_cast<String>(language_code(entry.to));
			out.push_back('\n');
		}
		return cppString(out);
	}

	const Dictionary& builtin_dictionary()
	{
		static const Dictionary dictionary = make_builtin();
		return dictionary;
	}

	void Translator::set_backend(
		std::function<cppString(const cppString&, Language, Language)> backend)
	{
		m_backend = std::move(backend);
	}

	cppString Translator::translate(const cppString& text,
		Language from, Language to) const
	{
		Language source = from;
		Language target = to;
		if (source == Language::Auto) source = detect(text);
		if (target == Language::Auto) target = counterpart(source);
		if (source == target || static_cast<String>(text).empty())
			return text;

		if (m_backend)
		{
			const cppString result = m_backend(text, source, target);
			if (!static_cast<String>(result).empty()) return result;
		}

		std::vector<Entry> rules;
		if (m_custom)
		{
			std::vector<Entry> custom = m_custom->entries(source, target);
			rules.insert(rules.end(), std::make_move_iterator(custom.begin()),
				std::make_move_iterator(custom.end()));
		}
		const std::vector<Entry> builtin = builtin_dictionary().entries(source, target);
		rules.insert(rules.end(), builtin.begin(), builtin.end());
		std::stable_sort(rules.begin(), rules.end(), [](const Entry& a,
			const Entry& b)
		{
			return static_cast<String>(a.source).size() >
				static_cast<String>(b.source).size();
		});

		const Bytes input = static_cast<String>(text);
		const bool fold = is_latin(source);
		Bytes out;
		Kind previous = Kind::None;
		std::size_t at = 0;
		while (at < input.size())
		{
			bool matched = false;
			for (const Entry& rule : rules)
			{
				const Bytes key = static_cast<String>(rule.source);
				if (!match_at(input, at, key, fold)) continue;
				Bytes replacement = static_cast<String>(rule.target);
				if (fold && !key.empty() && std::isupper(
					static_cast<unsigned char>(key[0])) &&
					std::islower(static_cast<unsigned char>(replacement[0])))
					capitalize_first(replacement);
				append_piece(out, previous, replacement);
				at += key.size();
				matched = true;
				break;
			}
			if (matched) continue;

			const char lead = input[at];
			if (is_ascii_space(lead))
			{
				// Chinese/Japanese/Korean do not separate words with spaces;
				// keeping the source spaces would produce "你好， 世界".
				if (is_latin(target)) append_piece(out, previous, Bytes(1, lead));
				++at;
				continue;
			}
			std::size_t end = next_codepoint(input, at);
			if (static_cast<unsigned char>(lead) < 0x80 &&
				(is_ascii_word_byte(static_cast<unsigned char>(lead)) ||
					lead == '\''))
			{
				// Consume an unknown Latin word as a unit; splitting it into
				// characters would insert spurious spaces ("i d e a").
				end = at + 1;
				while (end < input.size() &&
					(is_ascii_word_byte(static_cast<unsigned char>(input[end])) ||
						input[end] == '\'' || input[end] == '/'))
					++end;
			}
			append_piece(out, previous, input.substr(at, end - at));
			at = end;
		}
		if (is_latin(target) && !out.empty() &&
			std::islower(static_cast<unsigned char>(out[0])))
			capitalize_first(out);
		return cppString(out);
	}

	cppString Translator::to_english(const cppString& text, Language from) const
	{
		return translate(text, from, Language::English);
	}

	cppString Translator::to_chinese(const cppString& text, Language from) const
	{
		return translate(text, from, Language::Chinese);
	}

	cppString translate(const cppString& text, Language from, Language to)
	{
		return Translator{}.translate(text, from, to);
	}

	cppString to_english(const cppString& text, Language from)
	{
		return Translator{}.to_english(text, from);
	}

	cppString to_chinese(const cppString& text, Language from)
	{
		return Translator{}.to_chinese(text, from);
	}
}
