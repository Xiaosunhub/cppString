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

#ifndef CESL_STRING_H_
#define CESL_STRING_H_

#define CESL_VERSION_MAJOR 12
#define CESL_VERSION_MINOR 0
#define CESL_VERSION_PATCH 0
#define CESL_VERSION "12.0.0"

// Export control. A static library (the vcpkg default) needs no decoration;
// shared builds opt in with CESL_BUILD_SHARED / CESL_EXPORTS.
// Earlier releases hardcoded __declspec, which fails on non-MSVC toolchains.
#if defined(CESL_EXPORT)
    // A caller-supplied definition always wins.
#elif defined(CESL_BUILD_SHARED)
#   if defined(_WIN32)
#       if defined(CESL_EXPORTS)
#           define CESL_EXPORT __declspec(dllexport)
#       else
#           define CESL_EXPORT __declspec(dllimport)
#       endif
#   elif defined(__GNUC__) || defined(__clang__)
#       define CESL_EXPORT __attribute__((visibility("default")))
#   else
#       define CESL_EXPORT
#   endif
#else
#   define CESL_EXPORT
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


using StdString = std::basic_string<char, std::char_traits<char>, std::allocator<char>>;
using StdWString = std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>;
using StdString_view = std::basic_string_view<char, std::char_traits<char>>;

namespace CESL
{
    class [[nodiscard]] CESL_EXPORT String_Error : public std::exception
    {
    private:
        StdString message;

    public:
        explicit String_Error(const StdString& msg);
        explicit String_Error(const char* msg);

        [[nodiscard]] const char* what() const noexcept override;
    };

    class [[nodiscard]] CESL_EXPORT Index_Out_Of_Range : public CESL::String_Error
    {
    public:
        explicit Index_Out_Of_Range(const StdString& msg);
        explicit Index_Out_Of_Range(const char* msg);
    };

    class [[nodiscard]] CESL_EXPORT Empty_String : public CESL::String_Error
    {
    public:
        explicit Empty_String(const StdString& msg);
        explicit Empty_String(const char* msg);
    };

	class [[nodiscard]] CESL_EXPORT Invalid_Operation : public CESL::String_Error
    {
    public:
        explicit Invalid_Operation(const StdString& msg);
        explicit Invalid_Operation(const char* msg);
	};

    class [[nodiscard]] CESL_EXPORT Invalid_Conversion : public CESL::String_Error
    {
    public:
        explicit Invalid_Conversion(const StdString& msg);
        explicit Invalid_Conversion(const char* msg);
    };

	class [[nodiscard]] CESL_EXPORT Invalid_Argument : public CESL::String_Error
    {
    public:
		explicit Invalid_Argument(const StdString& msg);
		explicit Invalid_Argument(const char* msg);
	};

    class [[nodiscard]] CESL_EXPORT Invalid_Format : public CESL::String_Error
    {
    public:
        explicit Invalid_Format(const StdString & msg);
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
    class [[nodiscard]] basic_String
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
        using self_type              = basic_String;

        static constexpr size_type npos = base_type::npos;

        basic_String() = default;
        basic_String(const string_type& s)          : m_data(s) {}
        basic_String(string_type&& s) noexcept      : m_data(std::move(s)) {}
        basic_String(const CharT* s)                { if (s) m_data.assign(s); }
        basic_String(CharT ch)                      : m_data(1, ch) {}
        basic_String(size_type count, CharT ch)     : m_data(count, ch) {}
        basic_String(const CharT* s, size_type n)   { if (s) m_data.assign(s, n); }
        basic_String(std::initializer_list<CharT> s): m_data(s.begin(), s.end()) {}
        basic_String(std::vector<CharT> s)          : m_data(s.begin(), s.end()) {}
        basic_String(const basic_String&) = default;
        basic_String(basic_String&&) noexcept = default;
        basic_String& operator=(const basic_String&) = default;
        basic_String& operator=(basic_String&&) noexcept = default;
        basic_String& operator=(const string_type& s) { m_data = s; return *this; }
        basic_String& operator=(string_type&& s) noexcept { m_data = std::move(s); return *this; }
        basic_String& operator=(const CharT* s) { m_data = s ? s : string_type(); return *this; }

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

        basic_String& insert(pos_type pos, const basic_String& s)
        {
            if (pos > m_data.size()) throw CESL::Index_Out_Of_Range("Index out of range in insert.");
            m_data.insert(pos, s.m_data);
            return *this;
        }
        basic_String& insert(pos_type pos, const string_type& s)
        {
            if (pos > m_data.size()) throw CESL::Index_Out_Of_Range("Index out of range in insert.");
            m_data.insert(pos, s);
            return *this;
        }
        basic_String& insert(pos_type pos, const CharT* s)
        {
            if (pos > m_data.size()) throw CESL::Index_Out_Of_Range("Index out of range in insert.");
            m_data.insert(pos, s ? s : string_type().c_str());
            return *this;
        }
        basic_String& insert(pos_type pos, CharT ch)
        {
            if (pos > m_data.size()) throw CESL::Index_Out_Of_Range("Index out of range in insert.");
            m_data.insert(pos, 1, ch);
            return *this;
        }
        basic_String& erase(pos_type pos = 0, pos_type count = npos)
        {
            if (pos > m_data.size()) throw CESL::Index_Out_Of_Range("Index out of range in erase.");
            m_data.erase(pos, count);
            return *this;
        }
        basic_String& assign(const basic_String& s) { m_data = s.m_data; return *this; }
        basic_String& assign(const string_type& s) { m_data = s; return *this; }
        basic_String& assign(const CharT* s) { m_data = s ? s : string_type(); return *this; }
        basic_String& assign(pos_type count, CharT ch) { m_data.assign(count, ch); return *this; }
        void resize(size_type count) { m_data.resize(count); }
        void resize(size_type count, CharT fill) { m_data.resize(count, fill); }

        basic_String& append(const basic_String& s) { m_data.append(s.m_data); return *this; }
        basic_String& append(const string_type& s) { m_data.append(s); return *this; }
        basic_String& append(const CharT* s) { m_data.append(s ? s : string_type().c_str()); return *this; }
        basic_String& append(size_type count, CharT ch) { m_data.append(count, ch); return *this; }
        basic_String& operator+=(const basic_String& s) { return append(s); }
        basic_String& operator+=(const string_type& s) { return append(s); }
        basic_String& operator+=(const CharT* s) { return append(s); }
        basic_String& operator+=(CharT ch) { m_data += ch; return *this; }

        basic_String operator+(const basic_String& s) const
        {
            basic_String out(*this);
            return out.append(s);
        }
        basic_String operator+(const string_type& s) const
        {
            basic_String out(*this);
            return out.append(s);
        }
        basic_String operator+(const CharT* s) const
        {
            basic_String out(*this);
            return out.append(s);
        }
        basic_String operator+(CharT ch) const
        {
            basic_String out(*this);
            out.m_data += ch;
            return out;
        }
        friend basic_String operator+(CharT lhs, const basic_String& rhs)
        {
            basic_String out(rhs);
            out.m_data.insert(out.m_data.begin(), lhs);
            return out;
        }
        friend basic_String operator+(const CharT* lhs, const basic_String& rhs)
        {
            basic_String out(lhs);
            return out.append(rhs);
        }
        friend basic_String operator+(const string_type& lhs, const basic_String& rhs)
        {
            basic_String out(lhs);
            return out.append(rhs);
        }

        int compare(const basic_String& s) const { return m_data.compare(s.m_data); }
        int compare(const string_type& s) const { return m_data.compare(s); }
        int compare(const CharT* s) const { return m_data.compare(s ? s : string_type().c_str()); }

        pos_type find(const basic_String& s, pos_type pos = 0) const noexcept { return m_data.find(s.m_data, pos); }
        pos_type find(const string_type& s, pos_type pos = 0) const noexcept { return m_data.find(s, pos); }
        pos_type find(const CharT* s, pos_type pos = 0) const noexcept { return m_data.find(s ? s : string_type().c_str(), pos); }
        pos_type find(CharT ch, pos_type pos = 0) const noexcept { return m_data.find(ch, pos); }
        pos_type rfind(const basic_String& s, pos_type pos = npos) const noexcept { return m_data.rfind(s.m_data, pos); }
        pos_type rfind(const string_type& s, pos_type pos = npos) const noexcept { return m_data.rfind(s, pos); }
        pos_type rfind(const CharT* s, pos_type pos = npos) const noexcept { return m_data.rfind(s ? s : string_type().c_str(), pos); }
        pos_type rfind(CharT ch, pos_type pos = npos) const noexcept { return m_data.rfind(ch, pos); }
        pos_type find_first_of(const basic_String& s, pos_type pos = 0) const noexcept { return m_data.find_first_of(s.m_data, pos); }
        pos_type find_last_of(const basic_String& s, pos_type pos = npos) const noexcept { return m_data.find_last_of(s.m_data, pos); }

        basic_String substr(pos_type pos = 0, pos_type count = npos) const
        {
            if (pos > m_data.size()) throw CESL::Index_Out_Of_Range("Index out of range in substr.");
            return basic_String(m_data.substr(pos, count));
        }
        bool startsWith(const basic_String& s) const { return m_data.compare(0, s.size(), s.m_data) == 0; }
        bool startsWith(const string_type& s) const { return m_data.compare(0, s.size(), s) == 0; }
        bool startsWith(const CharT* s) const { return startsWith(string_type(s ? s : string_type().c_str())); }
        bool startsWith(CharT ch) const { return !m_data.empty() && Traits::eq(m_data.front(), ch); }
        bool endsWith(const basic_String& s) const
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
        bool contains(const basic_String& s) const { return find(s) != npos; }
        bool contains(const string_type& s) const { return find(s) != npos; }
        bool contains(const CharT* s) const { return find(s) != npos; }
        bool contains(CharT ch) const { return find(ch) != npos; }

        // Standard-library-style aliases (10.0.0).
        bool starts_with(const basic_String& s) const { return startsWith(s); }
        bool starts_with(const CharT* s) const { return startsWith(s); }
        bool starts_with(CharT ch) const { return startsWith(ch); }
        bool ends_with(const basic_String& s) const { return endsWith(s); }
        bool ends_with(const CharT* s) const { return endsWith(s); }
        bool ends_with(CharT ch) const { return endsWith(ch); }

        std::vector<basic_String> split(CharT delim) const
        {
            std::vector<basic_String> result;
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
        std::vector<basic_String> split(const basic_String& delim) const
        {
            return split(delim.m_data);
        }
        std::vector<basic_String> split(const string_type& delim) const
        {
            std::vector<basic_String> result;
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

        basic_String& toUpper()
        {
            for (auto& ch : m_data) ch = upper_char(ch);
            return *this;
        }
        basic_String& toLower()
        {
            for (auto& ch : m_data) ch = lower_char(ch);
            return *this;
        }
        basic_String copyUpper() const { return basic_String(*this).toUpper(); }
        basic_String copyLower() const { return basic_String(*this).toLower(); }
        basic_String& trim()
        {
            const CharT space = static_cast<CharT>(' ');
            const pos_type first = m_data.find_first_not_of(space);
            if (first == npos) { m_data.clear(); return *this; }
            const pos_type last = m_data.find_last_not_of(space);
            m_data = m_data.substr(first, last - first + 1);
            return *this;
        }
        basic_String& trim(CharT ch)
        {
            const pos_type first = m_data.find_first_not_of(ch);
            if (first == npos) { m_data.clear(); return *this; }
            const pos_type last = m_data.find_last_not_of(ch);
            m_data = m_data.substr(first, last - first + 1);
            return *this;
        }
        basic_String copyTrim() const { return basic_String(*this).trim(); }
        basic_String copyTrim(CharT ch) const { return basic_String(*this).trim(ch); }

        void push_back(CharT ch) { m_data.push_back(ch); }
        void pop_back() { m_data.pop_back(); }
        size_type count(CharT ch) const { return static_cast<size_type>(std::count(m_data.begin(), m_data.end(), ch)); }
        void reverse() { std::reverse(m_data.begin(), m_data.end()); }
        void swap(basic_String& other) noexcept { m_data.swap(other.m_data); }
        void reset() { m_data.clear(); }
        void reset(const string_type& s) { m_data = s; }
        void reset(string_type&& s) noexcept { m_data = std::move(s); }
        void reset(const CharT* s) { m_data = s ? s : string_type(); }
        void reset(const basic_String& s) { m_data = s.m_data; }
        void reset(basic_String&& s) noexcept { m_data = std::move(s.m_data); }

        auto operator<=>(const basic_String& rhs) const { return m_data <=> rhs.m_data; }
        bool operator==(const basic_String& rhs) const { return m_data == rhs.m_data; }

        friend std::basic_ostream<CharT>& operator<<(std::basic_ostream<CharT>& os,
            const basic_String& str)
        {
            return os << str.m_data;
        }
        friend std::basic_istream<CharT>& operator>>(std::basic_istream<CharT>& is,
            basic_String& str)
        {
            return is >> str.m_data;
        }
        friend std::basic_istream<CharT>& getline(std::basic_istream<CharT>& is,
            basic_String& str, CharT delim)
        {
            return std::getline(is, str.m_data, delim);
        }
    };

    template<>
    class [[nodiscard]] CESL_EXPORT basic_String<char, std::char_traits<char>, std::allocator<char>>
    {
        StdString m_data{};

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
        using iterator               = StdString::iterator;
        using const_iterator         = StdString::const_iterator;
        using reverse_iterator       = std::reverse_iterator<iterator>;
        using const_reverse_iterator = std::reverse_iterator<const_iterator>;
        using string_type            = StdString;
        using view_type              = StdString_view;
        using self_type              = basic_String;

        static constexpr auto npos{ static_cast<size_type>(-1) };

        friend std::istream& getline(std::istream& is, basic_String& str, char delim);

        basic_String();
        basic_String(const StdString& _data);
        basic_String(StdString&& _data);
        basic_String(const char* _data);
        basic_String(char _ch);
        basic_String(size_type _count, char _ch);
        basic_String(std::initializer_list<char> _data);
        basic_String(std::vector<char> _data);
        basic_String(std::set<char> _data);
        basic_String(const basic_String& _data);
        basic_String(basic_String&& _data) noexcept = default;
        // Binary-safe pointer + length construction (10.0.0 fix): the
        // historical (StdString, size_type) form silently truncated at the
        // first NUL because the string was strlen-built first.
        basic_String(const char* _data, size_type _size);
        // Arithmetic conversions deliberately exclude the character types:
        // a character is textual, not numeric (10.0.0 breaking fix — the
        // old behaviour turned String('x') into "120").
        template<typename T, typename = std::enable_if_t<std::is_arithmetic_v<T> && !is_char_type_v<T>>> basic_String(T num);
        template<typename T, typename = std::enable_if_t<std::is_floating_point_v<T>>> basic_String(T num, int precision);
		template<typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>> basic_String(std::vector<T> nums);
		template<typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>> basic_String(std::initializer_list<T> nums);
		template<typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>> basic_String(std::set<T> nums);

        basic_String& operator=(const basic_String&)      = default;
        basic_String& operator=(basic_String&&)           noexcept = default;
        basic_String& operator=(const StdString& s);
        basic_String& operator=(StdString&& s)             noexcept;
        basic_String& operator=(const char* cc);

        basic_String create_from_this()                 const;

        const StdString& s_str()      const& noexcept;
        StdString&& s_str() &&        noexcept;
        const char* c_str()        const noexcept;
        const char* data()         const noexcept;
        char* data()               noexcept;
		StdString operator*()         const;
        StdString& get_changable_string();

        explicit operator StdString() const &;
        explicit operator StdString() &&;
        explicit operator const char*() const;
        explicit operator bool() const;

        bool empty()                      const noexcept;
        size_type size()                  const noexcept;
        size_type length()                const noexcept;
        size_type capacity()              const noexcept;
        void reserve(size_type new_cap);
        void shrink_to_fit();

        void clear()                      noexcept;

        basic_String& insert(pos_type pos, const basic_String& str);
        basic_String& insert(pos_type pos, const StdString& str);
        basic_String& insert(pos_type pos, const char* str);
        basic_String& insert(pos_type pos, char ch);

        basic_String& erase(pos_type pos = 0, pos_type count = npos);

        basic_String& assign(const basic_String& str);
        basic_String& assign(const StdString& str);
        basic_String& assign(const char* str);
        basic_String& assign(pos_type count, char ch);

        void resize(size_type count);
        void resize(size_type count, char fill);

        int compare(const basic_String& rhs) const;
        int compare(const StdString& rhs) const;
        int compare(const char* rhs) const;

        pos_type rfind(const basic_String& s, pos_type pos = npos) const noexcept;
        pos_type rfind(const char* s, pos_type pos = npos)               const noexcept;
        pos_type rfind(char ch, pos_type pos = npos)                    const noexcept;

        basic_String& append(const StdString& _data);
        basic_String& append(const char* _data, size_type count);
        basic_String& append(const char* _data);
        basic_String& append(size_type count, char _data);

        template<class InputIt>
        basic_String& append(InputIt first, InputIt last);

        basic_String& operator+=(const basic_String& rhs);
        basic_String& operator+=(const StdString& rhs);
        basic_String& operator+=(const char* rhs);
        basic_String& operator+=(char ch);

        basic_String operator+(const basic_String& rhs) const;
        basic_String operator+(const StdString& rhs) const;
        basic_String operator+(const char* rhs) const;
        basic_String operator+(char rhs) const;
        friend basic_String operator+(const char* lhs, const basic_String& rhs);
        friend basic_String operator+(const StdString& lhs, const basic_String& rhs);
        friend basic_String operator+(char lhs, const basic_String& rhs);

        basic_String operator*(size_type n) const;
        basic_String& operator*=(size_type n);
		basic_String operator-(size_type n) const;
		basic_String& operator-=(size_type n);
        basic_String& operator--();

        basic_String& operator&=(const basic_String& rhs);
        basic_String& operator|=(const basic_String& rhs);
        basic_String& operator^=(const basic_String& rhs);

        basic_String operator&(const basic_String& rhs)     const;
        basic_String operator&(const StdString& rhs)    const;
        basic_String operator&(const char* rhs)           const;

        basic_String operator|(const basic_String& rhs)     const;
        basic_String operator|(const StdString& rhs)    const;
        basic_String operator|(const char* rhs)           const;

        basic_String operator^(const basic_String& rhs)     const;
        basic_String operator^(const StdString& rhs)    const;
        basic_String operator^(const char* rhs)           const;

        basic_String operator~()                          const = delete; 
        basic_String operator<<(size_type)                const = delete;
        basic_String operator>>(size_type)                const = delete;
        basic_String& operator<<=(size_type)              = delete;
        basic_String& operator>>=(size_type)              = delete;

        basic_String& operator-=(char ch)                 = delete;
        basic_String& operator-=(const basic_String& rhs)   = delete;
        basic_String& operator-=(const char* cc)          = delete;
        basic_String& operator-=(const StdString& rhs)  = delete;

        basic_String operator-(char ch)                   const = delete;
        basic_String operator-(const basic_String& rhs)     const = delete;
        basic_String operator-(const char* cc)            const = delete;
        basic_String operator-(const StdString& rhs)    const = delete;

        basic_String& operator*=(char ch)                 = delete;
        basic_String& operator*=(const basic_String& rhs)   = delete;
        basic_String& operator*=(const char* cc)          = delete;
        basic_String& operator*=(const StdString& rhs)  = delete;

        basic_String operator*(char ch)                   const = delete;
        basic_String operator*(const basic_String& rhs)     const = delete;
        basic_String operator*(const char* cc)            const = delete;
        basic_String operator*(const StdString& rhs)    const = delete;

        basic_String& operator/=(char ch)                 = delete;
        basic_String& operator/=(const basic_String& rhs)   = delete;
        basic_String& operator/=(const char* cc)          = delete;
        basic_String& operator/=(const StdString& rhs)  = delete;

        basic_String operator/(char ch)                   const = delete;
        basic_String operator/(const basic_String& rhs)     const = delete;
        basic_String operator/(const char* cc)            const = delete;
        basic_String operator/(const StdString& rhs)    const = delete;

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

        auto operator<=>(basic_String rhs) const { return m_data <=> rhs.m_data; }
        bool operator==(basic_String rhs) const { return m_data == rhs.m_data; }

        basic_String substr(pos_type pos = 0, pos_type count = npos) const;
        // Substring limited to [start_pos, end_pos); count == npos means "up to end_pos".
        // Named differently so a two-argument call is never ambiguous with substr(pos, count).
        basic_String substr_between(pos_type start_pos, pos_type end_pos, pos_type count = npos) const;

        pos_type find(const basic_String& s, pos_type pos = 0) const noexcept;
        pos_type find(const char* s, pos_type pos = 0)       const noexcept;
        pos_type find(char ch, pos_type pos = 0)             const noexcept;

		basic_String& replace(pos_type pos, pos_type count, const basic_String& str);
		basic_String& replace(pos_type pos, pos_type count, const char* s);
		basic_String& replace(pos_type pos, pos_type count, const StdString& str);

        basic_String& toUpper();
		basic_String& toLower();
        basic_String copyUpper() const;
		basic_String copyLower() const;

		basic_String& trimLeft();
		basic_String& trimRight();
		basic_String& trim();
		basic_String& trim(char ch);
        basic_String copyTrim() const;
        basic_String copyTrim(char ch) const;

        basic_String& replaceAll(const basic_String& from, const basic_String& to);
		basic_String copyReplaceAll(const basic_String& from, const basic_String& to);

		bool startsWith(const basic_String& prefix) const;
		bool startsWith(const char* prefix) const;
		bool startsWith(const StdString& prefix) const;
        bool startsWith(char ch) const;
        bool endsWith(const basic_String& suffix) const;
		bool endsWith(const char* suffix) const;
		bool endsWith(const StdString& suffix) const;
		bool endsWith(char ch) const;

		// Standard-library-style aliases (10.0.0).
		bool starts_with(const basic_String& prefix) const { return startsWith(prefix); }
		bool starts_with(const char* prefix) const { return startsWith(prefix); }
		bool starts_with(const StdString& prefix) const { return startsWith(prefix); }
		bool starts_with(char ch) const { return startsWith(ch); }
		bool ends_with(const basic_String& suffix) const { return endsWith(suffix); }
		bool ends_with(const char* suffix) const { return endsWith(suffix); }
		bool ends_with(const StdString& suffix) const { return endsWith(suffix); }
		bool ends_with(char ch) const { return endsWith(ch); }

		bool contains(const basic_String& subString) const;
		bool contains(const char* subString) const;
		bool contains(const StdString& subString) const;
		bool contains(char ch) const;
		bool contains(const std::initializer_list<char>& chars) const;
		bool contains(const std::vector<char>& chars) const;
		bool contains(const std::set<char>& chars) const;
		bool contains(const std::initializer_list<StdString>& subStrings) const;
		bool contains(const std::vector<StdString>& subStrings) const;
		bool contains(const std::set<StdString>& subStrings) const;
		bool contains(const std::initializer_list<basic_String>& subStrings) const;
		bool contains(const std::vector<basic_String>& subStrings) const;
		bool contains(const std::set<basic_String>& subStrings) const;
		bool contains(const std::initializer_list<const char*>& subStrings) const;
		bool contains(const std::vector<const char*>& subStrings) const;
		bool contains(const std::set<const char*>& subStrings) const;
		bool contains(const std::initializer_list<StdString_view>& subStrings) const;
		bool contains(const std::vector<StdString_view>& subStrings) const;
		bool contains(const std::set<StdString_view>& subStrings) const;

		template<typename T, typename = std::enable_if_t<std::is_arithmetic_v<T> && !is_char_type_v<T>>>
        basic_String& fromNumber(T num);
        
		template<typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>>
		T toNumber() const;

        template <typename... Args>
		basic_String& format(Args&&... args);

		template <typename... Args>
		basic_String concat(Args&&... args);

        void push_back(char c);
        void pop_back();

        bool matches(const basic_String& pattern) const;
		bool matches(const char* pattern) const;
		bool matches(const StdString& pattern) const;

		void regexReplace(const basic_String& pattern, const basic_String& replacement);
		void regexReplace(const char* pattern, const char* replacement);
		void regexReplace(const StdString& pattern, const StdString& replacement);

		basic_String& fromWide(const StdWString& wideStr);
		StdWString toWide() const;

		std::vector<basic_String> split(const basic_String& delimiter) const;
		std::vector<basic_String> split(const char* delimiter) const;
		std::vector<basic_String> split(const StdString& delimiter) const;
		std::vector<basic_String> split(char delimiter) const;

		size_type findFirstOf(const basic_String& chars, pos_type pos = 0) const;
		size_type findFirstOf(const char* chars, pos_type pos = 0) const;
		size_type findFirstOf(const StdString& chars, pos_type pos = 0) const;
		size_type findFirstOf(char ch, pos_type pos = 0) const;
		size_type findLastOf(const basic_String& chars, pos_type pos = npos) const;
		size_type findLastOf(const char* chars, pos_type pos = npos) const;
		size_type findLastOf(const StdString& chars, pos_type pos = npos) const;
		size_type findLastOf(char ch, pos_type pos = npos) const;

		size_type find_first_not_of(const basic_String& chars, pos_type pos = 0) const noexcept;
		size_type find_first_not_of(const char* chars, pos_type pos = 0) const noexcept;
		size_type find_first_not_of(char ch, pos_type pos = 0) const noexcept;
		size_type find_last_not_of(const basic_String& chars, pos_type pos = npos) const noexcept;
		size_type find_last_not_of(const char* chars, pos_type pos = npos) const noexcept;
		size_type find_last_not_of(char ch, pos_type pos = npos) const noexcept;

		size_type UTF8Length() const;
		size_type UTF8CharCount() const;

		basic_String UTF8SubString(size_type start, size_type length) const;
		basic_String UTF8SubString(size_type start) const;
		basic_String UTF8SubString(size_type start, size_type end, size_type length) const;

		void swap(basic_String& other) noexcept;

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

		void reset(const StdString& _data);
		void reset(StdString&& _data) noexcept;
		void reset(const char* _data) noexcept;
		void reset(const basic_String& _data);
		void reset(basic_String&& _data) noexcept;
        void reset();

		void reverse();

		size_type count(char ch) const;
		size_type count(const basic_String& str) const;
		size_type count(StdString_view str) const;

        void join(basic_String data);
		void join(const StdString& data);
		void join(const char* data);
		void join(char data);

        template<typename T>
		void remove_prefix(const T& prefix);
        template<typename T>
		void remove_suffix(const T& suffix);

        static basic_String create();

        template<typename Func>
        auto and_then(Func&& func)
        {
            return std::invoke(
                std::forward<Func>(func),
                std::forward<basic_String>(*this)
            );
        }

        ~basic_String()                                   = default;
    };
    using String   = basic_String<char>;
    using wString  = basic_String<wchar_t>;
    using u8String = basic_String<char8_t>;
    using u16String = basic_String<char16_t>;
    using u32String = basic_String<char32_t>;


    // ---- Template member definitions (must live in the header for implicit instantiation) ----

    template<typename T, typename>
    basic_String<char, std::char_traits<char>, std::allocator<char>>::basic_String(T num) : m_data(std::to_string(num)) {}

    template<typename T, typename>
    basic_String<char, std::char_traits<char>, std::allocator<char>>::basic_String(T num, int precision)
    {
        m_data = std::format("{:.{}f}", num, precision);
    }

    template<typename T, typename>
    basic_String<char, std::char_traits<char>, std::allocator<char>>::basic_String(std::vector<T> nums)
    {
        for (auto& num : nums) { m_data += static_cast<char>(num); }
    }

    template<typename T, typename>
    basic_String<char, std::char_traits<char>, std::allocator<char>>::basic_String(std::initializer_list<T> nums)
    {
        for (auto& num : nums) { m_data += static_cast<char>(num); }
    }

    template<typename T, typename>
    basic_String<char, std::char_traits<char>, std::allocator<char>>::basic_String(std::set<T> nums)
    {
        for (auto& num : nums) { m_data += static_cast<char>(num); }
    }

    template<class InputIt>
    String& basic_String<char, std::char_traits<char>, std::allocator<char>>::append(InputIt first, InputIt last)
    {
        m_data.append(first, last);
        return *this;
    }

    template<typename T, typename>
    String& basic_String<char, std::char_traits<char>, std::allocator<char>>::fromNumber(T num)
    {
        m_data = std::to_string(num);
        return *this;
    }

    template<typename T, typename>
    T basic_String<char, std::char_traits<char>, std::allocator<char>>::toNumber() const
    {
        if (m_data.empty()) {
            throw CESL::Invalid_Conversion("Cannot convert empty string to number.");
        }

        if constexpr (std::is_integral_v<T>) {
            T value{};

            const char* begin = m_data.data();
            const char* end = m_data.data() + m_data.size();

            auto [position, error] = std::from_chars(begin, end, value);

            if (error != std::errc{} || position != end) {
                throw CESL::Invalid_Conversion("Invalid conversion from string to number.");
            }

            return value;
        }
        else if constexpr (std::is_floating_point_v<T>) {
            StdString buffer(m_data);

            char* end = nullptr;
            errno = 0;

            long double value = std::strtold(buffer.c_str(), &end);

            if (end == buffer.c_str() || *end != '\0') {
                throw CESL::Invalid_Conversion("Invalid conversion from string to number.");
            }

            if (errno == ERANGE) {
                throw CESL::Invalid_Conversion("Conversion from string to number is out of range.");
            }

            // check target type range
            if (value > std::numeric_limits<T>::max() ||
                value < std::numeric_limits<T>::lowest()) {
                throw CESL::Invalid_Conversion("Conversion from string to number is out of range for the target type.");
            }

            return static_cast<T>(value);
        }
    }

    template<typename... Args>
    String& basic_String<char, std::char_traits<char>, std::allocator<char>>::format(Args&&... args)
    {
        const int formattedSize = std::snprintf(
            nullptr,
            0,
            m_data.c_str(),
            std::forward<Args>(args)...
        );

        if (formattedSize < 0) {
            throw CESL::Invalid_Format("Error during formatting.");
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
            throw CESL::Invalid_Format("Error during formatting.");
        }

        m_data.assign(buffer.get(), static_cast<std::size_t>(written));

        return *this;
    }

    template<typename... Args>
    String basic_String<char, std::char_traits<char>, std::allocator<char>>::concat(Args&&... args)
    {
        return (String{} + ... + String(std::forward<Args>(args)));
    }

    template<typename T>
    void basic_String<char, std::char_traits<char>, std::allocator<char>>::remove_prefix(const T& prefix)
    {
        StdString prefix_str;
        if constexpr (std::is_constructible_v<StdString_view, const T&>)
            prefix_str = StdString(StdString_view(prefix));
        else
            prefix_str = prefix.s_str();

        if (prefix_str.size() > m_data.size())
            throw CESL::Invalid_Argument("Prefix is longer than the string in remove_prefix.");

        if (!startsWith(prefix_str))
            throw CESL::Invalid_Argument("StdString does not start with the specified prefix in remove_prefix.");

        m_data.erase(0, prefix_str.size());
    }

    template<typename T>
    void basic_String<char, std::char_traits<char>, std::allocator<char>>::remove_suffix(const T& suffix)
    {
        StdString suffix_str;
        if constexpr (std::is_constructible_v<StdString_view, const T&>)
            suffix_str = StdString(StdString_view(suffix));
        else
            suffix_str = suffix.s_str();

        if (suffix_str.size() > m_data.size())
            throw CESL::Invalid_Argument("Suffix is longer than the string in remove_suffix.");

        if (!endsWith(suffix_str))
            throw CESL::Invalid_Argument("StdString does not end with the specified suffix in remove_suffix.");

        m_data.erase(m_data.size() - suffix_str.size(), suffix_str.size());
    }

    std::istream& getline(std::istream& is, String& str, char delim = '\n');

    // Enables std::swappable (ADL): required for std::movable / ranges algorithms.
    void swap(String& lhs, String& rhs) noexcept;

	String operator""_sp(const char* data, size_t size);
}

using std::istream, std::ostream;

istream& operator>>(istream& is, CESL::String& str);
ostream& operator<<(ostream& os, const CESL::String& str);

namespace std
{
    template<class CharT, class Traits, class Allocator>
    struct formatter<CESL::basic_String<CharT, Traits, Allocator>, CharT>
        : formatter<basic_string_view<CharT, Traits>, CharT>
    {
        template<class ParseContext>
        constexpr auto parse(ParseContext& ctx)
        {
            return formatter<basic_string_view<CharT, Traits>, CharT>::parse(ctx);
        }

        template<class FormatContext>
        auto format(const CESL::basic_String<CharT, Traits, Allocator>& value,
            FormatContext& ctx) const
        {
            return formatter<basic_string_view<CharT, Traits>, CharT>::format(
                typename CESL::basic_String<CharT, Traits, Allocator>::view_type(
                    value.c_str(), value.size()),
                ctx
            );
        }
    };
}

namespace std {
    template<class CharT, class Traits, class Allocator>
    struct hash<CESL::basic_String<CharT, Traits, Allocator>> {
        using string_type = CESL::basic_String<CharT, Traits, Allocator>;
        size_t operator()(const string_type& s) const noexcept {
            return std::hash<typename string_type::view_type>{}(
                typename string_type::view_type(s.c_str(), s.size()));
        }
    };
}

#endif