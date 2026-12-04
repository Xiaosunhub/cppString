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
#include "csurl.h"
#include "json.h"
#include "url.h"
#include "utf8.h"

#include <cstdlib>
#include <exception>
#include <string>

namespace cppstr::translate
{
	namespace
	{
		using Bytes = std::string;

		cppString provider_code(Language language, OnlineProvider provider)
		{
			const Language resolved = language == Language::Auto ?
				Language::English : language;
			if (provider == OnlineProvider::Google && resolved == Language::Chinese)
				return cppString("zh-CN");
			return language_code(resolved);
		}

		OnlineResult failure(const char* message, int status = 0)
		{
			OnlineResult result;
			result.ok = false;
			result.error = cppString(message);
			result.status = status;
			return result;
		}

		bool append_codepoint(Bytes& out, unsigned long value)
		{
			if (value == 0 || value > 0x10ffff ||
				(value >= 0xd800 && value <= 0xdfff))
				return false;
			out += static_cast<String>(utf8::from_codepoint(
				static_cast<char32_t>(value)));
			return true;
		}

		unsigned long parse_number(const Bytes& text, bool hex)
		{
			unsigned long value = 0;
			for (char ch : text)
			{
				unsigned digit = 0;
				if (ch >= '0' && ch <= '9') digit = static_cast<unsigned>(ch - '0');
				else if (hex && ch >= 'a' && ch <= 'f')
					digit = static_cast<unsigned>(ch - 'a' + 10);
				else if (hex && ch >= 'A' && ch <= 'F')
					digit = static_cast<unsigned>(ch - 'A' + 10);
				else return 0;
				value = value * (hex ? 16ul : 10ul) + digit;
				if (value > 0x10ffff) return 0;
			}
			return value;
		}

		cppString decode_html_entities(const cppString& text)
		{
			const Bytes input = static_cast<String>(text);
			Bytes out;
			out.reserve(input.size());
			for (std::size_t at = 0; at < input.size();)
			{
				if (input[at] != '&')
				{
					out.push_back(input[at++]);
					continue;
				}
				const std::size_t end = input.find(';', at + 1);
				if (end == Bytes::npos || end - at > 16)
				{
					out.push_back(input[at++]);
					continue;
				}
				const Bytes name = input.substr(at + 1, end - at - 1);
				bool decoded = false;
				if (name == "amp") { out.push_back('&'); decoded = true; }
				else if (name == "lt") { out.push_back('<'); decoded = true; }
				else if (name == "gt") { out.push_back('>'); decoded = true; }
				else if (name == "quot") { out.push_back('"'); decoded = true; }
				else if (name == "apos") { out.push_back('\''); decoded = true; }
				else if (name.size() > 1 && name[0] == '#')
				{
					const bool hex = name[1] == 'x' || name[1] == 'X';
					const Bytes digits = hex ? name.substr(2) : name.substr(1);
					decoded = !digits.empty() &&
						append_codepoint(out, parse_number(digits, hex));
				}
				if (decoded) at = end + 1;
				else out.push_back(input[at++]);
			}
			return cppString(out);
		}

		cppString maybe_decode(const cppString& text, bool decode)
		{
			return decode ? decode_html_entities(text) : text;
		}

		OnlineResult parse_mymemory(const cppString& body, bool decode)
		{
			try
			{
				const json::Value root = json::parse(body);
				int status = 0;
				const json::Value& raw_status = root["responseStatus"];
				if (raw_status.is_number())
					status = static_cast<int>(raw_status.as_number());
				else if (raw_status.is_string())
					status = std::atoi(static_cast<String>(
						raw_status.as_string()).c_str());
				const json::Value& detail = root["responseDetails"];
				const String detail_holder = detail.is_string() ?
					static_cast<String>(detail.as_string()) : String{};
				const char* detail_text = detail_holder.empty() ?
					nullptr : detail_holder.c_str();

				const json::Value& data = root["responseData"];
				if (!data.is_object())
					return failure(detail_text == nullptr ?
						"mymemory: missing responseData" : detail_text, status);
				const json::Value& translated = data["translatedText"];
				if (!translated.is_string())
					return failure(detail_text == nullptr ?
						"mymemory: missing translatedText" : detail_text, status);
				if (status != 0 && status != 200)
					return failure(detail_text == nullptr ?
						"mymemory: request rejected" : detail_text, status);

				const cppString text = maybe_decode(translated.as_string(), decode);
				if (static_cast<String>(text).empty())
					return failure("mymemory: empty translation", status);
				OnlineResult result;
				result.ok = true;
				result.text = text;
				result.status = status;
				return result;
			}
			catch (const std::exception& error)
			{
				return failure(error.what() == nullptr ?
					"mymemory: malformed response" : error.what());
			}
			catch (...)
			{
				return failure("mymemory: malformed response");
			}
		}

		OnlineResult parse_google(const cppString& body, bool decode)
		{
			try
			{
				const json::Value root = json::parse(body);
				if (!root.is_array() || root.size() == 0)
					return failure("google: expected a JSON array");
				const json::Value& segments = root[0];
				if (!segments.is_array())
					return failure("google: missing translation segments");
				Bytes out;
				for (std::size_t i = 0; i < segments.size(); ++i)
				{
					const json::Value& segment = segments[i];
					if (!segment.is_array() || segment.size() == 0 ||
						!segment[0].is_string())
						continue;
					out += static_cast<String>(segment[0].as_string());
				}
				if (out.empty())
					return failure("google: empty translation");
				OnlineResult result;
				result.ok = true;
				result.text = maybe_decode(cppString(out), decode);
				return result;
			}
			catch (const std::exception& error)
			{
				return failure(error.what() == nullptr ?
					"google: malformed response" : error.what());
			}
			catch (...)
			{
				return failure("google: malformed response");
			}
		}
	}

	cppString online_request_url(const cppString& text, Language from,
		Language to, const OnlineOptions& options)
	{
		const cppString encoded_text = url::encode(text);
		const Language resolved_from = from == Language::Auto ?
			detect(text) : from;
		const Language resolved_to = to == Language::Auto ?
			(resolved_from == Language::English ? Language::Chinese :
				Language::English) : to;
		const cppString source = provider_code(resolved_from, options.provider);
		const cppString target = provider_code(resolved_to, options.provider);
		const Bytes encoded_key = static_cast<String>(url::encode(options.api_key));
		Bytes url_text;

		if (options.provider == OnlineProvider::MyMemory)
		{
			url_text = "https://api.mymemory.translated.net/get?q=";
			url_text += static_cast<String>(encoded_text);
			url_text += "&langpair=";
			url_text += static_cast<String>(url::encode(source + "|" + target));
			if (!encoded_key.empty())
				url_text += "&key=" + encoded_key;
		}
		else
		{
			url_text = "https://translate.googleapis.com/translate_a/single?client=gtx";
			url_text += "&sl=" + static_cast<String>(source);
			url_text += "&tl=" + static_cast<String>(target);
			url_text += "&dt=t&q=" + static_cast<String>(encoded_text);
			if (!encoded_key.empty())
				url_text += "&key=" + encoded_key;
		}
		return cppString(url_text);
	}

	OnlineResult parse_online_response(const cppString& body,
		OnlineProvider provider, bool decode_entities)
	{
		return provider == OnlineProvider::MyMemory ?
			parse_mymemory(body, decode_entities) :
			parse_google(body, decode_entities);
	}

	OnlineResult online_translate(const cppString& text, Language from,
		Language to, const OnlineOptions& options)
	{
		if (static_cast<String>(text).empty())
			return failure("translate: empty input");

		const cppString request = online_request_url(text, from, to, options);
		if (options.fetch)
		{
			try
			{
				return parse_online_response(options.fetch(request),
					options.provider, options.decode_entities);
			}
			catch (const std::exception& error)
			{
				return failure(error.what() == nullptr ?
					"translate: fetch failed" : error.what());
			}
			catch (...)
			{
				return failure("translate: fetch failed");
			}
		}

		csurl::Options http;
		http.timeout_ms = options.timeout_ms > 0 ? options.timeout_ms : 15000;
		csurl::Response response;
		try
		{
			response = csurl::get(request, http);
		}
		catch (const std::exception& error)
		{
			return failure(error.what() == nullptr ?
				"translate: request failed" : error.what());
		}
		catch (...)
		{
			return failure("translate: request failed");
		}
		if (!response.ok())
		{
			const Bytes detail = static_cast<String>(response.error);
			return failure(detail.empty() ? "translate: HTTP request failed" :
				detail.c_str(), response.status);
		}
		OnlineResult result = parse_online_response(response.body,
			options.provider, options.decode_entities);
		result.status = response.status;
		return result;
	}

	OnlineResult online_lookup(const cppString& word, Language from,
		Language to, const OnlineOptions& options)
	{
		return online_translate(word, from, to, options);
	}

	std::function<cppString(const cppString&, Language, Language)>
		online_backend(const OnlineOptions& options)
	{
		return [options](const cppString& text, Language from, Language to)
		{
			const OnlineResult result = online_translate(text, from, to, options);
			return result.ok ? result.text : cppString{};
		};
	}

	void enable_online(Translator& translator, const OnlineOptions& options)
	{
		translator.set_backend(online_backend(options));
	}
}
