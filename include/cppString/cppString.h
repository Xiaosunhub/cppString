// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_

// ======================================================================
//    ___ ____  ____  ____ _____ ____  ___ _   _  ____
//   / __|  _ \|  _ \/ ___|_   _|  _ \|_ _| \ | |/ ___|
//  | (__| |_) | |_) \___ \ | | | |_) || ||  \| | |  _
//   \___| .__/|  __/ ___) || | |  _ < | || |\  | |_| |
//       |_|   |_|   |____/ |_| |_| \_\___|_| \_|\____|
//
//  C P P S T R I N G  -  a modern C++ string utility library
//  (formerly StringPlus / Twine / StringToolkit)
// ======================================================================
//
//
//Copyright(c)[2025][Ender_]
//
//Permission is hereby granted, free of charge, to any person obtaining a copy
//of this software and associated documentation files(the "Software"), to deal
//in the Software without restriction, including without limitation the rights
//to use, copy, modify, merge, publish, distribute, sublicense, and /or sell
//copies of the Software, and to permit persons to whom the Software is
//furnished to do so, subject to the following conditions :
//
//The above copyright notice and this permission notice shall be included in all
//copies or substantial portions of the Software.
//
//THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
//IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
//FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
//AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
//LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
//OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
//SOFTWARE.

#ifndef CPPSTRING_CPPSTRING_H_
#define CPPSTRING_CPPSTRING_H_

#define CPPSTRING_VERSION_MAJOR 10
#define CPPSTRING_VERSION_MINOR 0
#define CPPSTRING_VERSION_PATCH 0
#define CPPSTRING_VERSION "10.0.0"

// Export control. A static library (the vcpkg default) needs no decoration;
// shared builds opt in with CPPSTRING_BUILD_SHARED / CPPSTRING_EXPORTS.
// Earlier releases hardcoded __declspec, which fails on non-MSVC toolchains.
#if defined(CPPSTRING_EXPORT)
    // A caller-supplied definition always wins.
#elif defined(CPPSTRING_BUILD_SHARED)
#   if defined(_WIN32)
#       if defined(CPPSTRING_EXPORTS)
#           define CPPSTRING_EXPORT __declspec(dllexport)
#       else
#           define CPPSTRING_EXPORT __declspec(dllimport)
#       endif
#   elif defined(__GNUC__) || defined(__clang__)
#       define CPPSTRING_EXPORT __attribute__((visibility("default")))
#   else
#       define CPPSTRING_EXPORT
#   endif
#else
#   define CPPSTRING_EXPORT
#endif

#include <iostream>
#include <string>
#include <vector>
#include <initializer_list>
#include <algorithm>
#include <cctype>
#include <memory>
#include <cstdio>
#include <utility>
#include <sstream>
#include <iomanip>
#include <regex>
#include <locale>
#include <functional>
#include <map>
#include <cstdlib>
#include <type_traits>
#include <format>
#include <set>
#include <exception>
#include <stdexcept>
#include <cerrno>
#include <cstring>
#include <charconv>
#include <limits>
#include <fstream>
#include <cwctype>

// std::basic_string / basic_string_view are already instantiated by the
// standard library; re-instantiating them here creates duplicate symbols on
// non-MSVC toolchains, so the library only aliases them (see below).


using String = std::basic_string<char, std::char_traits<char>, std::allocator<char>>;
using wString = std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>;
using String_view = std::basic_string_view<char, std::char_traits<char>>;

namespace cppstr
{
    class [[nodiscard]] CPPSTRING_EXPORT String_Error : public std::exception
    {
    private:
        String message;

    public:
        explicit String_Error(const String& msg);
        explicit String_Error(const char* msg);

        [[nodiscard]] const char* what() const noexcept override;
    };

    class [[nodiscard]] CPPSTRING_EXPORT Index_Out_Of_Range : public cppstr::String_Error
    {
    public:
        explicit Index_Out_Of_Range(const String& msg);
        explicit Index_Out_Of_Range(const char* msg);
    };

    class [[nodiscard]] CPPSTRING_EXPORT Empty_String : public cppstr::String_Error
    {
    public:
        explicit Empty_String(const String& msg);
        explicit Empty_String(const char* msg);
    };

	class [[nodiscard]] CPPSTRING_EXPORT Invalid_Operation : public cppstr::String_Error
    {
    public:
        explicit Invalid_Operation(const String& msg);
        explicit Invalid_Operation(const char* msg);
	};

    class [[nodiscard]] CPPSTRING_EXPORT Invalid_Conversion : public cppstr::String_Error
    {
    public:
        explicit Invalid_Conversion(const String& msg);
        explicit Invalid_Conversion(const char* msg);
    };

	class [[nodiscard]] CPPSTRING_EXPORT Invalid_Argument : public cppstr::String_Error
    {
    public:
		explicit Invalid_Argument(const String& msg);
		explicit Invalid_Argument(const char* msg);
	};

    class [[nodiscard]] CPPSTRING_EXPORT Invalid_Format : public cppstr::String_Error
    {
    public:
        explicit Invalid_Format(const String & msg);
        explicit Invalid_Format(const char* msg);
    };

    // ------------------------------------------------------------------
    //  Character-type predicate. Used to keep characters textual: the
    //  arithmetic-conversion constructors must not treat a char literal
    //  as a number (10.0.0 breaking fix).
    // ------------------------------------------------------------------
    template<typename T>
    struct is_char_type : std::false_type {};
    template<> struct is_char_type<char>                : std::true_type {};
    template<> struct is_char_type<wchar_t>             : std::true_type {};
    template<> struct is_char_type<char8_t>             : std::true_type {};
    template<> struct is_char_type<char16_t>            : std::true_type {};
    template<> struct is_char_type<char32_t>            : std::true_type {};
    template<typename T>
    inline constexpr bool is_char_type_v = is_char_type<T>::value;

    // ------------------------------------------------------------------
    //  Standard-library-style primary template. The char instantiation is
    //  fully specialised below so the historical extended API is preserved;
    //  this primary template supplies the portable core for every character
    //  type (char, wchar_t, char8_t, char16_t, char32_t).
    // ------------------------------------------------------------------
    template<class CharT,
             class Traits = std::char_traits<CharT>,
             class Allocator = std::allocator<CharT>>
    class [[nodiscard]] basic_cppString
    {
        using base_type = std::basic_string<CharT, Traits, Allocator>;
        base_type m_data{};

        static CharT upper_char(CharT ch)
        {
            if constexpr (std::is_same_v<CharT, wchar_t>)
                return static_cast<CharT>(std::towupper(static_cast<wint_t>(ch)));
            else
                return static_cast<CharT>(std::toupper(static_cast<unsigned char>(ch)));
        }

        static CharT lower_char(CharT ch)
        {
            if constexpr (std::is_same_v<CharT, wchar_t>)
                return static_cast<CharT>(std::towlower(static_cast<wint_t>(ch)));
            else
                return static_cast<CharT>(std::tolower(static_cast<unsigned char>(ch)));
        }

    public:
        using traits_type            = Traits;
        using allocator_type         = Allocator;
        using value_type             = CharT;
        using size_type              = typename base_type::size_type;
        using difference_type        = typename base_type::difference_type;
        using pos_type               = size_type;
        using reference              = CharT&;
        using const_reference        = const CharT&;
        using pointer                = CharT*;
        using const_pointer          = const CharT*;
        using iterator               = typename base_type::iterator;
        using const_iterator         = typename base_type::const_iterator;
        using reverse_iterator       = typename base_type::reverse_iterator;
        using const_reverse_iterator = typename base_type::const_reverse_iterator;
        using string_type            = base_type;
        using view_type              = std::basic_string_view<CharT, Traits>;
        using self_type              = basic_cppString;

        static constexpr size_type npos = base_type::npos;

        basic_cppString() = default;
        basic_cppString(const string_type& s)          : m_data(s) {}
        basic_cppString(string_type&& s) noexcept      : m_data(std::move(s)) {}
        basic_cppString(const CharT* s)                { if (s) m_data.assign(s); }
        basic_cppString(CharT ch)                      : m_data(1, ch) {}
        basic_cppString(size_type count, CharT ch)     : m_data(count, ch) {}
        basic_cppString(const CharT* s, size_type n)   { if (s) m_data.assign(s, n); }
        basic_cppString(std::initializer_list<CharT> s): m_data(s.begin(), s.end()) {}
        basic_cppString(std::vector<CharT> s)          : m_data(s.begin(), s.end()) {}
        basic_cppString(const basic_cppString&) = default;
        basic_cppString(basic_cppString&&) noexcept = default;
        basic_cppString& operator=(const basic_cppString&) = default;
        basic_cppString& operator=(basic_cppString&&) noexcept = default;
        basic_cppString& operator=(const string_type& s) { m_data = s; return *this; }
        basic_cppString& operator=(string_type&& s) noexcept { m_data = std::move(s); return *this; }
        basic_cppString& operator=(const CharT* s) { m_data = s ? s : string_type(); return *this; }

        const string_type& s_str() const& noexcept { return m_data; }
        string_type&& s_str() && noexcept { return std::move(m_data); }
        string_type str() const { return m_data; }
        const CharT* c_str() const noexcept { return m_data.c_str(); }
        const CharT* data() const noexcept { return m_data.data(); }
        CharT* data() noexcept { return m_data.data(); }
        explicit operator string_type() const& { return m_data; }
        explicit operator string_type() && { return std::move(m_data); }
        explicit operator bool() const noexcept { return !m_data.empty(); }

        bool empty() const noexcept { return m_data.empty(); }
        size_type size() const noexcept { return m_data.size(); }
        size_type length() const noexcept { return m_data.length(); }
        size_type capacity() const noexcept { return m_data.capacity(); }
        void reserve(size_type n) { m_data.reserve(n); }
        void shrink_to_fit() { m_data.shrink_to_fit(); }
        void clear() noexcept { m_data.clear(); }

        reference operator[](size_type pos) { return m_data[pos]; }
        const_reference operator[](size_type pos) const { return m_data[pos]; }
        reference at(size_type pos) { return m_data.at(pos); }
        const_reference at(size_type pos) const { return m_data.at(pos); }
        reference front() { return m_data.front(); }
        const_reference front() const { return m_data.front(); }
        reference back() { return m_data.back(); }
        const_reference back() const { return m_data.back(); }

        iterator begin() noexcept { return m_data.begin(); }
        const_iterator begin() const noexcept { return m_data.begin(); }
        const_iterator cbegin() const noexcept { return m_data.cbegin(); }
        iterator end() noexcept { return m_data.end(); }
        const_iterator end() const noexcept { return m_data.end(); }
        const_iterator cend() const noexcept { return m_data.cend(); }
        reverse_iterator rbegin() noexcept { return m_data.rbegin(); }
        const_reverse_iterator rbegin() const noexcept { return m_data.rbegin(); }
        const_reverse_iterator crbegin() const noexcept { return m_data.crbegin(); }
        reverse_iterator rend() noexcept { return m_data.rend(); }
        const_reverse_iterator rend() const noexcept { return m_data.rend(); }
        const_reverse_iterator crend() const noexcept { return m_data.crend(); }

        basic_cppString& insert(pos_type pos, const basic_cppString& s)
        {
            if (pos > m_data.size()) throw cppstr::Index_Out_Of_Range("Index out of range in insert.");
            m_data.insert(pos, s.m_data);
            return *this;
        }
        basic_cppString& insert(pos_type pos, const string_type& s)
        {
            if (pos > m_data.size()) throw cppstr::Index_Out_Of_Range("Index out of range in insert.");
            m_data.insert(pos, s);
            return *this;
        }
        basic_cppString& insert(pos_type pos, const CharT* s)
        {
            if (pos > m_data.size()) throw cppstr::Index_Out_Of_Range("Index out of range in insert.");
            m_data.insert(pos, s ? s : string_type().c_str());
            return *this;
        }
        basic_cppString& insert(pos_type pos, CharT ch)
        {
            if (pos > m_data.size()) throw cppstr::Index_Out_Of_Range("Index out of range in insert.");
            m_data.insert(pos, 1, ch);
            return *this;
        }
        basic_cppString& erase(pos_type pos = 0, pos_type count = npos)
        {
            if (pos > m_data.size()) throw cppstr::Index_Out_Of_Range("Index out of range in erase.");
            m_data.erase(pos, count);
            return *this;
        }
        basic_cppString& assign(const basic_cppString& s) { m_data = s.m_data; return *this; }
        basic_cppString& assign(const string_type& s) { m_data = s; return *this; }
        basic_cppString& assign(const CharT* s) { m_data = s ? s : string_type(); return *this; }
        basic_cppString& assign(pos_type count, CharT ch) { m_data.assign(count, ch); return *this; }
        void resize(size_type count) { m_data.resize(count); }
        void resize(size_type count, CharT fill) { m_data.resize(count, fill); }

        basic_cppString& append(const basic_cppString& s) { m_data.append(s.m_data); return *this; }
        basic_cppString& append(const string_type& s) { m_data.append(s); return *this; }
        basic_cppString& append(const CharT* s) { m_data.append(s ? s : string_type().c_str()); return *this; }
        basic_cppString& append(size_type count, CharT ch) { m_data.append(count, ch); return *this; }
        basic_cppString& operator+=(const basic_cppString& s) { return append(s); }
        basic_cppString& operator+=(const string_type& s) { return append(s); }
        basic_cppString& operator+=(const CharT* s) { return append(s); }
        basic_cppString& operator+=(CharT ch) { m_data += ch; return *this; }

        basic_cppString operator+(const basic_cppString& s) const
        {
            basic_cppString out(*this);
            return out.append(s);
        }
        basic_cppString operator+(const string_type& s) const
        {
            basic_cppString out(*this);
            return out.append(s);
        }
        basic_cppString operator+(const CharT* s) const
        {
            basic_cppString out(*this);
            return out.append(s);
        }
        basic_cppString operator+(CharT ch) const
        {
            basic_cppString out(*this);
            out.m_data += ch;
            return out;
        }
        friend basic_cppString operator+(CharT lhs, const basic_cppString& rhs)
        {
            basic_cppString out(rhs);
            out.m_data.insert(out.m_data.begin(), lhs);
            return out;
        }
        friend basic_cppString operator+(const CharT* lhs, const basic_cppString& rhs)
        {
            basic_cppString out(lhs);
            return out.append(rhs);
        }
        friend basic_cppString operator+(const string_type& lhs, const basic_cppString& rhs)
        {
            basic_cppString out(lhs);
            return out.append(rhs);
        }

        int compare(const basic_cppString& s) const { return m_data.compare(s.m_data); }
        int compare(const string_type& s) const { return m_data.compare(s); }
        int compare(const CharT* s) const { return m_data.compare(s ? s : string_type().c_str()); }

        pos_type find(const basic_cppString& s, pos_type pos = 0) const noexcept { return m_data.find(s.m_data, pos); }
        pos_type find(const string_type& s, pos_type pos = 0) const noexcept { return m_data.find(s, pos); }
        pos_type find(const CharT* s, pos_type pos = 0) const noexcept { return m_data.find(s ? s : string_type().c_str(), pos); }
        pos_type find(CharT ch, pos_type pos = 0) const noexcept { return m_data.find(ch, pos); }
        pos_type rfind(const basic_cppString& s, pos_type pos = npos) const noexcept { return m_data.rfind(s.m_data, pos); }
        pos_type rfind(const string_type& s, pos_type pos = npos) const noexcept { return m_data.rfind(s, pos); }
        pos_type rfind(const CharT* s, pos_type pos = npos) const noexcept { return m_data.rfind(s ? s : string_type().c_str(), pos); }
        pos_type rfind(CharT ch, pos_type pos = npos) const noexcept { return m_data.rfind(ch, pos); }
        pos_type find_first_of(const basic_cppString& s, pos_type pos = 0) const noexcept { return m_data.find_first_of(s.m_data, pos); }
        pos_type find_last_of(const basic_cppString& s, pos_type pos = npos) const noexcept { return m_data.find_last_of(s.m_data, pos); }

        basic_cppString substr(pos_type pos = 0, pos_type count = npos) const
        {
            if (pos > m_data.size()) throw cppstr::Index_Out_Of_Range("Index out of range in substr.");
            return basic_cppString(m_data.substr(pos, count));
        }
        bool startsWith(const basic_cppString& s) const { return m_data.compare(0, s.size(), s.m_data) == 0; }
        bool startsWith(const string_type& s) const { return m_data.compare(0, s.size(), s) == 0; }
        bool startsWith(const CharT* s) const { return startsWith(string_type(s ? s : string_type().c_str())); }
        bool startsWith(CharT ch) const { return !m_data.empty() && Traits::eq(m_data.front(), ch); }
        bool endsWith(const basic_cppString& s) const
        {
            return s.size() <= m_data.size() &&
                m_data.compare(m_data.size() - s.size(), s.size(), s.m_data) == 0;
        }
        bool endsWith(const string_type& s) const
        {
            return s.size() <= m_data.size() &&
                m_data.compare(m_data.size() - s.size(), s.size(), s) == 0;
        }
        bool endsWith(const CharT* s) const { return endsWith(string_type(s ? s : string_type().c_str())); }
        bool endsWith(CharT ch) const { return !m_data.empty() && Traits::eq(m_data.back(), ch); }
        bool contains(const basic_cppString& s) const { return find(s) != npos; }
        bool contains(const string_type& s) const { return find(s) != npos; }
        bool contains(const CharT* s) const { return find(s) != npos; }
        bool contains(CharT ch) const { return find(ch) != npos; }

        // Standard-library-style aliases (10.0.0).
        bool starts_with(const basic_cppString& s) const { return startsWith(s); }
        bool starts_with(const CharT* s) const { return startsWith(s); }
        bool starts_with(CharT ch) const { return startsWith(ch); }
        bool ends_with(const basic_cppString& s) const { return endsWith(s); }
        bool ends_with(const CharT* s) const { return endsWith(s); }
        bool ends_with(CharT ch) const { return endsWith(ch); }

        std::vector<basic_cppString> split(CharT delim) const
        {
            std::vector<basic_cppString> result;
            pos_type start = 0;
            while (start <= m_data.size())
            {
                const pos_type at = m_data.find(delim, start);
                result.emplace_back(m_data.substr(start, at == npos ? npos : at - start));
                if (at == npos) break;
                start = at + 1;
            }
            return result;
        }
        std::vector<basic_cppString> split(const basic_cppString& delim) const
        {
            return split(delim.m_data);
        }
        std::vector<basic_cppString> split(const string_type& delim) const
        {
            std::vector<basic_cppString> result;
            if (delim.empty()) { result.emplace_back(*this); return result; }
            pos_type start = 0;
            while (start <= m_data.size())
            {
                const pos_type at = m_data.find(delim, start);
                result.emplace_back(m_data.substr(start, at == npos ? npos : at - start));
                if (at == npos) break;
                start = at + delim.size();
            }
            return result;
        }

        basic_cppString& toUpper()
        {
            for (auto& ch : m_data) ch = upper_char(ch);
            return *this;
        }
        basic_cppString& toLower()
        {
            for (auto& ch : m_data) ch = lower_char(ch);
            return *this;
        }
        basic_cppString copyUpper() const { return basic_cppString(*this).toUpper(); }
        basic_cppString copyLower() const { return basic_cppString(*this).toLower(); }
        basic_cppString& trim()
        {
            const CharT space = static_cast<CharT>(' ');
            const pos_type first = m_data.find_first_not_of(space);
            if (first == npos) { m_data.clear(); return *this; }
            const pos_type last = m_data.find_last_not_of(space);
            m_data = m_data.substr(first, last - first + 1);
            return *this;
        }
        basic_cppString& trim(CharT ch)
        {
            const pos_type first = m_data.find_first_not_of(ch);
            if (first == npos) { m_data.clear(); return *this; }
            const pos_type last = m_data.find_last_not_of(ch);
            m_data = m_data.substr(first, last - first + 1);
            return *this;
        }
        basic_cppString copyTrim() const { return basic_cppString(*this).trim(); }
        basic_cppString copyTrim(CharT ch) const { return basic_cppString(*this).trim(ch); }

        void push_back(CharT ch) { m_data.push_back(ch); }
        void pop_back() { m_data.pop_back(); }
        size_type count(CharT ch) const { return static_cast<size_type>(std::count(m_data.begin(), m_data.end(), ch)); }
        void reverse() { std::reverse(m_data.begin(), m_data.end()); }
        void swap(basic_cppString& other) noexcept { m_data.swap(other.m_data); }
        void reset() { m_data.clear(); }
        void reset(const string_type& s) { m_data = s; }
        void reset(string_type&& s) noexcept { m_data = std::move(s); }
        void reset(const CharT* s) { m_data = s ? s : string_type(); }
        void reset(const basic_cppString& s) { m_data = s.m_data; }
        void reset(basic_cppString&& s) noexcept { m_data = std::move(s.m_data); }

        auto operator<=>(const basic_cppString& rhs) const { return m_data <=> rhs.m_data; }
        bool operator==(const basic_cppString& rhs) const { return m_data == rhs.m_data; }

        friend std::basic_ostream<CharT>& operator<<(std::basic_ostream<CharT>& os,
            const basic_cppString& str)
        {
            return os << str.m_data;
        }
        friend std::basic_istream<CharT>& operator>>(std::basic_istream<CharT>& is,
            basic_cppString& str)
        {
            return is >> str.m_data;
        }
        friend std::basic_istream<CharT>& getline(std::basic_istream<CharT>& is,
            basic_cppString& str, CharT delim)
        {
            return std::getline(is, str.m_data, delim);
        }
    };

    template<>
    class [[nodiscard]] CPPSTRING_EXPORT basic_cppString<char, std::char_traits<char>, std::allocator<char>>
    {
        String m_data{};

    public:
        using traits_type            = std::char_traits<char>;
        using allocator_type         = std::allocator<char>;
        using value_type             = char;
        using size_type              = std::size_t;
        using difference_type        = std::ptrdiff_t;
        using pos_type               = size_type;
        using reference              = char&;
        using const_reference        = const char&;
        using pointer                = char*;
        using const_pointer          = const char*;
        using iterator               = String::iterator;
        using const_iterator         = String::const_iterator;
        using reverse_iterator       = std::reverse_iterator<iterator>;
        using const_reverse_iterator = std::reverse_iterator<const_iterator>;
        using string_type            = String;
        using view_type              = String_view;
        using self_type              = basic_cppString;

        static constexpr auto npos{ static_cast<size_type>(-1) };

        friend std::istream& getline(std::istream& is, basic_cppString& str, char delim);

        basic_cppString();
        basic_cppString(const String& _data);
        basic_cppString(String&& _data);
        basic_cppString(const char* _data);
        basic_cppString(char _ch);
        basic_cppString(size_type _count, char _ch);
        basic_cppString(std::initializer_list<char> _data);
        basic_cppString(std::vector<char> _data);
        basic_cppString(std::set<char> _data);
        basic_cppString(const basic_cppString& _data);
        basic_cppString(basic_cppString&& _data) noexcept = default;
        // Binary-safe pointer + length construction (10.0.0 fix): the
        // historical (String, size_type) form silently truncated at the
        // first NUL because the string was strlen-built first.
        basic_cppString(const char* _data, size_type _size);
        // Arithmetic conversions deliberately exclude the character types:
        // a character is textual, not numeric (10.0.0 breaking fix — the
        // old behaviour turned cppString('x') into "120").
        template<typename T, typename = std::enable_if_t<std::is_arithmetic_v<T> && !is_char_type_v<T>>> basic_cppString(T num);
        template<typename T, typename = std::enable_if_t<std::is_floating_point_v<T>>> basic_cppString(T num, int precision);
		template<typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>> basic_cppString(std::vector<T> nums);
		template<typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>> basic_cppString(std::initializer_list<T> nums);
		template<typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>> basic_cppString(std::set<T> nums);

        basic_cppString& operator=(const basic_cppString&)      = default;
        basic_cppString& operator=(basic_cppString&&)           noexcept = default;
        basic_cppString& operator=(const String& s);
        basic_cppString& operator=(String&& s)             noexcept;
        basic_cppString& operator=(const char* cc);

        basic_cppString create_from_this()                 const;

        const String& s_str()      const& noexcept;
        String&& s_str() &&        noexcept;
        const char* c_str()        const noexcept;
        const char* data()         const noexcept;
        char* data()               noexcept;
		String operator*()         const;
        String& get_changable_string();

        explicit operator String() const &;
        explicit operator String() &&;
        explicit operator const char*() const;
        explicit operator bool() const;

        bool empty()                      const noexcept;
        size_type size()                  const noexcept;
        size_type length()                const noexcept;
        size_type capacity()              const noexcept;
        void reserve(size_type new_cap);
        void shrink_to_fit();

        void clear()                      noexcept;

        basic_cppString& insert(pos_type pos, const basic_cppString& str);
        basic_cppString& insert(pos_type pos, const String& str);
        basic_cppString& insert(pos_type pos, const char* str);
        basic_cppString& insert(pos_type pos, char ch);

        basic_cppString& erase(pos_type pos = 0, pos_type count = npos);

        basic_cppString& assign(const basic_cppString& str);
        basic_cppString& assign(const String& str);
        basic_cppString& assign(const char* str);
        basic_cppString& assign(pos_type count, char ch);

        void resize(size_type count);
        void resize(size_type count, char fill);

        int compare(const basic_cppString& rhs) const;
        int compare(const String& rhs) const;
        int compare(const char* rhs) const;

        pos_type rfind(const basic_cppString& s, pos_type pos = npos) const noexcept;
        pos_type rfind(const char* s, pos_type pos = npos)               const noexcept;
        pos_type rfind(char ch, pos_type pos = npos)                    const noexcept;

        basic_cppString& append(const String& _data);
        basic_cppString& append(const char* _data, size_type count);
        basic_cppString& append(const char* _data);
        basic_cppString& append(size_type count, char _data);

        template<class InputIt>
        basic_cppString& append(InputIt first, InputIt last);

        basic_cppString& operator+=(const basic_cppString& rhs);
        basic_cppString& operator+=(const String& rhs);
        basic_cppString& operator+=(const char* rhs);
        basic_cppString& operator+=(char ch);

        basic_cppString operator+(const basic_cppString& rhs) const;
        basic_cppString operator+(const String& rhs) const;
        basic_cppString operator+(const char* rhs) const;
        basic_cppString operator+(char rhs) const;
        friend basic_cppString operator+(const char* lhs, const basic_cppString& rhs);
        friend basic_cppString operator+(const String& lhs, const basic_cppString& rhs);
        friend basic_cppString operator+(char lhs, const basic_cppString& rhs);

        basic_cppString operator*(size_type n) const;
        basic_cppString& operator*=(size_type n);
		basic_cppString operator-(size_type n) const;
		basic_cppString& operator-=(size_type n);
        basic_cppString& operator--();

        basic_cppString& operator&=(const basic_cppString& rhs);
        basic_cppString& operator|=(const basic_cppString& rhs);
        basic_cppString& operator^=(const basic_cppString& rhs);

        basic_cppString operator&(const basic_cppString& rhs)     const;
        basic_cppString operator&(const String& rhs)    const;
        basic_cppString operator&(const char* rhs)           const;

        basic_cppString operator|(const basic_cppString& rhs)     const;
        basic_cppString operator|(const String& rhs)    const;
        basic_cppString operator|(const char* rhs)           const;

        basic_cppString operator^(const basic_cppString& rhs)     const;
        basic_cppString operator^(const String& rhs)    const;
        basic_cppString operator^(const char* rhs)           const;

        basic_cppString operator~()                          const = delete; 
        basic_cppString operator<<(size_type)                const = delete;
        basic_cppString operator>>(size_type)                const = delete;
        basic_cppString& operator<<=(size_type)              = delete;
        basic_cppString& operator>>=(size_type)              = delete;

        basic_cppString& operator-=(char ch)                 = delete;
        basic_cppString& operator-=(const basic_cppString& rhs)   = delete;
        basic_cppString& operator-=(const char* cc)          = delete;
        basic_cppString& operator-=(const String& rhs)  = delete;

        basic_cppString operator-(char ch)                   const = delete;
        basic_cppString operator-(const basic_cppString& rhs)     const = delete;
        basic_cppString operator-(const char* cc)            const = delete;
        basic_cppString operator-(const String& rhs)    const = delete;

        basic_cppString& operator*=(char ch)                 = delete;
        basic_cppString& operator*=(const basic_cppString& rhs)   = delete;
        basic_cppString& operator*=(const char* cc)          = delete;
        basic_cppString& operator*=(const String& rhs)  = delete;

        basic_cppString operator*(char ch)                   const = delete;
        basic_cppString operator*(const basic_cppString& rhs)     const = delete;
        basic_cppString operator*(const char* cc)            const = delete;
        basic_cppString operator*(const String& rhs)    const = delete;

        basic_cppString& operator/=(char ch)                 = delete;
        basic_cppString& operator/=(const basic_cppString& rhs)   = delete;
        basic_cppString& operator/=(const char* cc)          = delete;
        basic_cppString& operator/=(const String& rhs)  = delete;

        basic_cppString operator/(char ch)                   const = delete;
        basic_cppString operator/(const basic_cppString& rhs)     const = delete;
        basic_cppString operator/(const char* cc)            const = delete;
        basic_cppString operator/(const String& rhs)    const = delete;

        char& operator[](size_type pos);
        const char& operator[](size_type pos)           const;

        char& at(size_type pos);
        const char& at(size_type pos)                   const;

        char& front();
        const char& front()                             const;
        char& back();
        const char& back()                              const;

        iterator begin()                                noexcept;
        const_iterator begin()                          const noexcept;
        const_iterator cbegin()                         const noexcept;
        iterator end()                                  noexcept;
        const_iterator end()                            const noexcept;
        const_iterator cend()                           const noexcept;
        reverse_iterator rbegin()                       noexcept;
        const_reverse_iterator rbegin()                 const noexcept;
        const_reverse_iterator crbegin()                const noexcept;
        reverse_iterator rend()                         noexcept;
        const_reverse_iterator rend()                   const noexcept;
        const_reverse_iterator crend()                  const noexcept;

        auto operator<=>(basic_cppString rhs) const { return m_data <=> rhs.m_data; }
        bool operator==(basic_cppString rhs) const { return m_data == rhs.m_data; }

        basic_cppString substr(pos_type pos = 0, pos_type count = npos) const;
        // Substring limited to [start_pos, end_pos); count == npos means "up to end_pos".
        // Named differently so a two-argument call is never ambiguous with substr(pos, count).
        basic_cppString substr_between(pos_type start_pos, pos_type end_pos, pos_type count = npos) const;

        pos_type find(const basic_cppString& s, pos_type pos = 0) const noexcept;
        pos_type find(const char* s, pos_type pos = 0)       const noexcept;
        pos_type find(char ch, pos_type pos = 0)             const noexcept;

		basic_cppString& replace(pos_type pos, pos_type count, const basic_cppString& str);
		basic_cppString& replace(pos_type pos, pos_type count, const char* s);
		basic_cppString& replace(pos_type pos, pos_type count, const String& str);

        basic_cppString& toUpper();
		basic_cppString& toLower();
        basic_cppString copyUpper() const;
		basic_cppString copyLower() const;

		basic_cppString& trimLeft();
		basic_cppString& trimRight();
		basic_cppString& trim();
		basic_cppString& trim(char ch);
        basic_cppString copyTrim() const;
        basic_cppString copyTrim(char ch) const;

        basic_cppString& replaceAll(const basic_cppString& from, const basic_cppString& to);
		basic_cppString copyReplaceAll(const basic_cppString& from, const basic_cppString& to);

		bool startsWith(const basic_cppString& prefix) const;
		bool startsWith(const char* prefix) const;
		bool startsWith(const String& prefix) const;
        bool startsWith(char ch) const;
        bool endsWith(const basic_cppString& suffix) const;
		bool endsWith(const char* suffix) const;
		bool endsWith(const String& suffix) const;
		bool endsWith(char ch) const;

		// Standard-library-style aliases (10.0.0).
		bool starts_with(const basic_cppString& prefix) const { return startsWith(prefix); }
		bool starts_with(const char* prefix) const { return startsWith(prefix); }
		bool starts_with(const String& prefix) const { return startsWith(prefix); }
		bool starts_with(char ch) const { return startsWith(ch); }
		bool ends_with(const basic_cppString& suffix) const { return endsWith(suffix); }
		bool ends_with(const char* suffix) const { return endsWith(suffix); }
		bool ends_with(const String& suffix) const { return endsWith(suffix); }
		bool ends_with(char ch) const { return endsWith(ch); }

		bool contains(const basic_cppString& subString) const;
		bool contains(const char* subString) const;
		bool contains(const String& subString) const;
		bool contains(char ch) const;
		bool contains(const std::initializer_list<char>& chars) const;
		bool contains(const std::vector<char>& chars) const;
		bool contains(const std::set<char>& chars) const;
		bool contains(const std::initializer_list<String>& subStrings) const;
		bool contains(const std::vector<String>& subStrings) const;
		bool contains(const std::set<String>& subStrings) const;
		bool contains(const std::initializer_list<basic_cppString>& subStrings) const;
		bool contains(const std::vector<basic_cppString>& subStrings) const;
		bool contains(const std::set<basic_cppString>& subStrings) const;
		bool contains(const std::initializer_list<const char*>& subStrings) const;
		bool contains(const std::vector<const char*>& subStrings) const;
		bool contains(const std::set<const char*>& subStrings) const;
		bool contains(const std::initializer_list<String_view>& subStrings) const;
		bool contains(const std::vector<String_view>& subStrings) const;
		bool contains(const std::set<String_view>& subStrings) const;

		template<typename T, typename = std::enable_if_t<std::is_arithmetic_v<T> && !is_char_type_v<T>>>
        basic_cppString& fromNumber(T num);
        
		template<typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>>
		T toNumber() const;

        template <typename... Args>
		basic_cppString& format(Args&&... args);

		template <typename... Args>
		basic_cppString concat(Args&&... args);

        void push_back(char c);
        void pop_back();

        bool matches(const basic_cppString& pattern) const;
		bool matches(const char* pattern) const;
		bool matches(const String& pattern) const;

		void regexReplace(const basic_cppString& pattern, const basic_cppString& replacement);
		void regexReplace(const char* pattern, const char* replacement);
		void regexReplace(const String& pattern, const String& replacement);

		basic_cppString& fromWide(const wString& wideStr);
		wString toWide() const;

		std::vector<basic_cppString> split(const basic_cppString& delimiter) const;
		std::vector<basic_cppString> split(const char* delimiter) const;
		std::vector<basic_cppString> split(const String& delimiter) const;
		std::vector<basic_cppString> split(char delimiter) const;

		size_type findFirstOf(const basic_cppString& chars, pos_type pos = 0) const;
		size_type findFirstOf(const char* chars, pos_type pos = 0) const;
		size_type findFirstOf(const String& chars, pos_type pos = 0) const;
		size_type findFirstOf(char ch, pos_type pos = 0) const;
		size_type findLastOf(const basic_cppString& chars, pos_type pos = npos) const;
		size_type findLastOf(const char* chars, pos_type pos = npos) const;
		size_type findLastOf(const String& chars, pos_type pos = npos) const;
		size_type findLastOf(char ch, pos_type pos = npos) const;

		size_type find_first_not_of(const basic_cppString& chars, pos_type pos = 0) const noexcept;
		size_type find_first_not_of(const char* chars, pos_type pos = 0) const noexcept;
		size_type find_first_not_of(char ch, pos_type pos = 0) const noexcept;
		size_type find_last_not_of(const basic_cppString& chars, pos_type pos = npos) const noexcept;
		size_type find_last_not_of(const char* chars, pos_type pos = npos) const noexcept;
		size_type find_last_not_of(char ch, pos_type pos = npos) const noexcept;

		size_type UTF8Length() const;
		size_type UTF8CharCount() const;

		basic_cppString UTF8SubString(size_type start, size_type length) const;
		basic_cppString UTF8SubString(size_type start) const;
		basic_cppString UTF8SubString(size_type start, size_type end, size_type length) const;

		void swap(basic_cppString& other) noexcept;

        bool is_clear() const noexcept;
		bool is_empty() const noexcept;
		bool is_not_empty() const noexcept;
		bool is_not_clear() const noexcept;
		bool is_whitespace() const noexcept;
        bool is_not_whitespace() const noexcept;
		bool is_digit() const noexcept;
        bool is_not_digit() const noexcept;
		bool is_alpha() const noexcept;
		bool is_not_alpha() const noexcept;
		bool is_alnum() const noexcept;
		bool is_not_alnum() const noexcept;
		bool is_lower() const noexcept;
		bool is_not_lower() const noexcept;
		bool is_upper() const noexcept;
		bool is_not_upper() const noexcept;
		bool is_ascii() const noexcept;
		bool is_not_ascii() const noexcept;
		bool is_printable() const noexcept;
		bool is_not_printable() const noexcept;
		bool is_graphical() const noexcept;
		bool is_not_graphical() const noexcept;
		bool is_punctuation() const noexcept;
		bool is_not_punctuation() const noexcept;
		bool is_control() const noexcept;
		bool is_not_control() const noexcept;
		bool is_hex() const noexcept;
		bool is_not_hex() const noexcept;
		bool is_base64() const noexcept;
		bool is_not_base64() const noexcept;
		bool is_utf8() const noexcept;
		bool is_not_utf8() const noexcept;
		bool is_regex_string() const noexcept;
		bool is_not_regex_string() const noexcept;

		void reset(const String& _data);
		void reset(String&& _data) noexcept;
		void reset(const char* _data) noexcept;
		void reset(const basic_cppString& _data);
		void reset(basic_cppString&& _data) noexcept;
        void reset();

		void reverse();

		size_type count(char ch) const;
		size_type count(const basic_cppString& str) const;
		size_type count(String_view str) const;

        void join(basic_cppString data);
		void join(const String& data);
		void join(const char* data);
		void join(char data);

        template<typename T>
		void remove_prefix(const T& prefix);
        template<typename T>
		void remove_suffix(const T& suffix);

        static basic_cppString create();

        template<typename Func>
        auto and_then(Func&& func)
        {
            return std::invoke(
                std::forward<Func>(func),
                std::forward<basic_cppString>(*this)
            );
        }

        ~basic_cppString()                                   = default;
    };
    using cppString   = basic_cppString<char>;
    using wcppString  = basic_cppString<wchar_t>;
    using u8cppString = basic_cppString<char8_t>;
    using u16cppString = basic_cppString<char16_t>;
    using u32cppString = basic_cppString<char32_t>;


    // ---- Template member definitions (must live in the header for implicit instantiation) ----

    template<typename T, typename>
    basic_cppString<char, std::char_traits<char>, std::allocator<char>>::basic_cppString(T num) : m_data(std::to_string(num)) {}

    template<typename T, typename>
    basic_cppString<char, std::char_traits<char>, std::allocator<char>>::basic_cppString(T num, int precision)
    {
        m_data = std::format("{:.{}f}", num, precision);
    }

    template<typename T, typename>
    basic_cppString<char, std::char_traits<char>, std::allocator<char>>::basic_cppString(std::vector<T> nums)
    {
        for (auto& num : nums) { m_data += static_cast<char>(num); }
    }

    template<typename T, typename>
    basic_cppString<char, std::char_traits<char>, std::allocator<char>>::basic_cppString(std::initializer_list<T> nums)
    {
        for (auto& num : nums) { m_data += static_cast<char>(num); }
    }

    template<typename T, typename>
    basic_cppString<char, std::char_traits<char>, std::allocator<char>>::basic_cppString(std::set<T> nums)
    {
        for (auto& num : nums) { m_data += static_cast<char>(num); }
    }

    template<class InputIt>
    cppString& basic_cppString<char, std::char_traits<char>, std::allocator<char>>::append(InputIt first, InputIt last)
    {
        m_data.append(first, last);
        return *this;
    }

    template<typename T, typename>
    cppString& basic_cppString<char, std::char_traits<char>, std::allocator<char>>::fromNumber(T num)
    {
        m_data = std::to_string(num);
        return *this;
    }

    template<typename T, typename>
    T basic_cppString<char, std::char_traits<char>, std::allocator<char>>::toNumber() const
    {
        if (m_data.empty()) {
            throw cppstr::Invalid_Conversion("Cannot convert empty string to number.");
        }

        if constexpr (std::is_integral_v<T>) {
            T value{};

            const char* begin = m_data.data();
            const char* end = m_data.data() + m_data.size();

            auto [position, error] = std::from_chars(begin, end, value);

            if (error != std::errc{} || position != end) {
                throw cppstr::Invalid_Conversion("Invalid conversion from string to number.");
            }

            return value;
        }
        else if constexpr (std::is_floating_point_v<T>) {
            String buffer(m_data);

            char* end = nullptr;
            errno = 0;

            long double value = std::strtold(buffer.c_str(), &end);

            if (end == buffer.c_str() || *end != '\0') {
                throw cppstr::Invalid_Conversion("Invalid conversion from string to number.");
            }

            if (errno == ERANGE) {
                throw cppstr::Invalid_Conversion("Conversion from string to number is out of range.");
            }

            // check target type range
            if (value > std::numeric_limits<T>::max() ||
                value < std::numeric_limits<T>::lowest()) {
                throw cppstr::Invalid_Conversion("Conversion from string to number is out of range for the target type.");
            }

            return static_cast<T>(value);
        }
    }

    template<typename... Args>
    cppString& basic_cppString<char, std::char_traits<char>, std::allocator<char>>::format(Args&&... args)
    {
        const int formattedSize = std::snprintf(
            nullptr,
            0,
            m_data.c_str(),
            std::forward<Args>(args)...
        );

        if (formattedSize < 0) {
            throw cppstr::Invalid_Format("Error during formatting.");
        }

        const std::size_t bufferSize =
            static_cast<std::size_t>(formattedSize) + 1;

        auto buffer = std::make_unique<char[]>(bufferSize);

        const int written = std::snprintf(
            buffer.get(),
            bufferSize,
            m_data.c_str(),
            std::forward<Args>(args)...
        );

        if (written < 0 || written != formattedSize) {
            throw cppstr::Invalid_Format("Error during formatting.");
        }

        m_data.assign(buffer.get(), static_cast<std::size_t>(written));

        return *this;
    }

    template<typename... Args>
    cppString basic_cppString<char, std::char_traits<char>, std::allocator<char>>::concat(Args&&... args)
    {
        return (cppString{} + ... + cppString(std::forward<Args>(args)));
    }

    template<typename T>
    void basic_cppString<char, std::char_traits<char>, std::allocator<char>>::remove_prefix(const T& prefix)
    {
        String prefix_str;
        if constexpr (std::is_constructible_v<String_view, const T&>)
            prefix_str = String(String_view(prefix));
        else
            prefix_str = prefix.s_str();

        if (prefix_str.size() > m_data.size())
            throw cppstr::Invalid_Argument("Prefix is longer than the string in remove_prefix.");

        if (!startsWith(prefix_str))
            throw cppstr::Invalid_Argument("String does not start with the specified prefix in remove_prefix.");

        m_data.erase(0, prefix_str.size());
    }

    template<typename T>
    void basic_cppString<char, std::char_traits<char>, std::allocator<char>>::remove_suffix(const T& suffix)
    {
        String suffix_str;
        if constexpr (std::is_constructible_v<String_view, const T&>)
            suffix_str = String(String_view(suffix));
        else
            suffix_str = suffix.s_str();

        if (suffix_str.size() > m_data.size())
            throw cppstr::Invalid_Argument("Suffix is longer than the string in remove_suffix.");

        if (!endsWith(suffix_str))
            throw cppstr::Invalid_Argument("String does not end with the specified suffix in remove_suffix.");

        m_data.erase(m_data.size() - suffix_str.size(), suffix_str.size());
    }

    std::istream& getline(std::istream& is, cppString& str, char delim = '\n');

    // Enables std::swappable (ADL): required for std::movable / ranges algorithms.
    void swap(cppString& lhs, cppString& rhs) noexcept;

	cppString operator""_sp(const char* data, size_t size);
}

using std::istream, std::ostream;

istream& operator>>(istream& is, cppstr::cppString& str);
ostream& operator<<(ostream& os, const cppstr::cppString& str);

namespace std
{
    template<class CharT, class Traits, class Allocator>
    struct formatter<cppstr::basic_cppString<CharT, Traits, Allocator>, CharT>
        : formatter<basic_string_view<CharT, Traits>, CharT>
    {
        template<class ParseContext>
        constexpr auto parse(ParseContext& ctx)
        {
            return formatter<basic_string_view<CharT, Traits>, CharT>::parse(ctx);
        }

        template<class FormatContext>
        auto format(const cppstr::basic_cppString<CharT, Traits, Allocator>& value,
            FormatContext& ctx) const
        {
            return formatter<basic_string_view<CharT, Traits>, CharT>::format(
                typename cppstr::basic_cppString<CharT, Traits, Allocator>::view_type(
                    value.c_str(), value.size()),
                ctx
            );
        }
    };
}

namespace std {
    template<class CharT, class Traits, class Allocator>
    struct hash<cppstr::basic_cppString<CharT, Traits, Allocator>> {
        using string_type = cppstr::basic_cppString<CharT, Traits, Allocator>;
        size_t operator()(const string_type& s) const noexcept {
            return std::hash<typename string_type::view_type>{}(
                typename string_type::view_type(s.c_str(), s.size()));
        }
    };
}

#endif