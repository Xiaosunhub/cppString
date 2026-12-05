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

#ifndef CPPSTRING_STRING_VIEW_H_
#define CPPSTRING_STRING_VIEW_H_

#include "cppString.h"

#include <compare>
#include <concepts>
#include <cstddef>
#include <format>
#include <functional>
#include <iterator>
#include <ranges>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

namespace cppstr {

// =====================================================================
//  cppString_view — a non-owning read-only view over a contiguous
//  character sequence, modelled on std::basic_string_view (C++17/20/23).
//
//  The primary template works for any character type; the char
//  instantiation is aliased as cppString_view so it mirrors the core
//  cppString class the same way std::string_view mirrors std::string.
//  The view never allocates and never owns data: the referenced buffer
//  must outlive the view. cppString_view is header-only.
// =====================================================================

template <typename CharT, typename Traits = std::char_traits<CharT>>
class basic_cppString_view
{
public:
    // --- standard-style member types (mirrors std::basic_string_view) ---
    using traits_type               = Traits;
    using value_type                = CharT;
    using pointer                   = CharT*;
    using const_pointer             = const CharT*;
    using reference                 = CharT&;
    using const_reference           = const CharT&;
    using size_type                 = std::size_t;
    using difference_type           = std::ptrdiff_t;
    using const_iterator            = const CharT*;
    using iterator                  = const_iterator;
    using const_reverse_iterator    = std::reverse_iterator<const_iterator>;
    using reverse_iterator          = const_reverse_iterator;
    using string_type               = std::basic_string<CharT, Traits>;
    using view_type                 = std::basic_string_view<CharT, Traits>;
    using self_type                 = basic_cppString_view;

    static constexpr size_type npos = static_cast<size_type>(-1);

    // --- constructors ---
    constexpr basic_cppString_view() noexcept : data_(nullptr), size_(0) {}
    constexpr basic_cppString_view(const self_type&) noexcept = default;
    constexpr self_type& operator=(const self_type&) noexcept = default;

    constexpr basic_cppString_view(const_pointer s) noexcept
        : data_(s), size_(s != nullptr ? static_cast<size_type>(Traits::length(s)) : 0) {}

    constexpr basic_cppString_view(const_pointer s, size_type count) noexcept
        : data_(s), size_(count) {}

    // Iterator-pair constructor (C++23 style): works for pointers and
    // contiguous iterators with a sized sentinel.
    template <typename It, typename End>
        requires (std::contiguous_iterator<It> &&
            std::sized_sentinel_for<End, It> &&
            std::is_convertible_v<std::iter_reference_t<It>, const_reference>)
    constexpr basic_cppString_view(It first, End last) noexcept
        : data_(std::to_address(first)),
          size_(static_cast<size_type>(last - first)) {}

    // Range constructor (C++23 style). Accepts any borrowed contiguous
    // sized range of the right character type (cppString, std::string,
    // std::vector<CharT>, ...). String literals and pointers are excluded
    // so they keep matching the pointer constructors above.
    template <typename R>
        requires (std::ranges::contiguous_range<R> &&
            std::ranges::sized_range<R> &&
            std::ranges::borrowed_range<R> &&
            std::is_convertible_v<std::ranges::range_value_t<R>*, const_pointer> &&
            !std::is_convertible_v<R, const_pointer>)
    constexpr basic_cppString_view(R&& r) noexcept
        : data_(std::ranges::data(r)),
          size_(static_cast<size_type>(std::ranges::size(r))) {}

    // Interop with std::basic_string_view: implicit conversion from, and
    // an explicit conversion back (the explicit form keeps mixed
    // comparisons with std::string_view unambiguous).
    constexpr basic_cppString_view(view_type v) noexcept
        : data_(v.data()), size_(v.size()) {}

    constexpr explicit operator view_type() const noexcept
    {
        return view_type(data_, size_);
    }

    // Explicit conversion to an owning string (to_string mirrors the
    // conventional accessor found on other view types).
    constexpr explicit operator string_type() const
    {
        return string_type(data_, size_);
    }

    [[nodiscard]] constexpr string_type to_string() const
    {
        return string_type(data_, size_);
    }

    // --- iterators ---
    [[nodiscard]] constexpr const_iterator begin() const noexcept { return data_; }
    [[nodiscard]] constexpr const_iterator end() const noexcept { return data_ + size_; }
    [[nodiscard]] constexpr const_iterator cbegin() const noexcept { return data_; }
    [[nodiscard]] constexpr const_iterator cend() const noexcept { return data_ + size_; }
    [[nodiscard]] constexpr const_reverse_iterator rbegin() const noexcept
    { return const_reverse_iterator(end()); }
    [[nodiscard]] constexpr const_reverse_iterator rend() const noexcept
    { return const_reverse_iterator(begin()); }
    [[nodiscard]] constexpr const_reverse_iterator crbegin() const noexcept
    { return const_reverse_iterator(end()); }
    [[nodiscard]] constexpr const_reverse_iterator crend() const noexcept
    { return const_reverse_iterator(begin()); }

    // --- capacity ---
    [[nodiscard]] constexpr size_type size() const noexcept { return size_; }
    [[nodiscard]] constexpr size_type length() const noexcept { return size_; }
    [[nodiscard]] constexpr bool empty() const noexcept { return size_ == 0; }
    [[nodiscard]] static constexpr size_type max_size() noexcept
    { return npos - static_cast<size_type>(1); }

    // --- element access ---
    [[nodiscard]] constexpr const_pointer data() const noexcept { return data_; }

    [[nodiscard]] constexpr const_reference operator[](size_type index) const noexcept
    { return data_[index]; }

    [[nodiscard]] constexpr const_reference at(size_type index) const
    {
        if (index >= size_)
            throw Index_Out_Of_Range("cppString_view: index out of range");
        return data_[index];
    }

    [[nodiscard]] constexpr const_reference front() const noexcept { return data_[0]; }
    [[nodiscard]] constexpr const_reference back() const noexcept { return data_[size_ - 1]; }

    // --- modifiers ---
    constexpr void remove_prefix(size_type count) noexcept
    {
        count = count < size_ ? count : size_;
        data_ += count;
        size_ -= count;
    }

    constexpr void remove_suffix(size_type count) noexcept
    {
        size_ -= count < size_ ? count : size_;
    }

    constexpr void swap(self_type& other) noexcept
    {
        const_pointer tmp_data = data_;
        const size_type tmp_size = size_;
        data_ = other.data_;
        size_ = other.size_;
        other.data_ = tmp_data;
        other.size_ = tmp_size;
    }

    // --- operations ---
    constexpr size_type copy(pointer dest, size_type count = npos,
        size_type pos = 0) const
    {
        if (pos > size_)
            throw Index_Out_Of_Range("cppString_view: copy position out of range");
        count = count < size_ - pos ? count : size_ - pos;
        if (count != 0)
            Traits::copy(dest, data_ + pos, count);
        return count;
    }

    [[nodiscard]] constexpr self_type substr(size_type pos = 0,
        size_type count = npos) const
    {
        if (pos > size_)
            throw Index_Out_Of_Range("cppString_view: substr position out of range");
        const size_type rest = size_ - pos;
        return self_type(data_ + pos, count < rest ? count : rest);
    }

    [[nodiscard]] constexpr int compare(self_type other) const noexcept
    {
        const size_type rlen = size_ < other.size_ ? size_ : other.size_;
        const int r = rlen != 0 ? Traits::compare(data_, other.data_, rlen) : 0;
        if (r != 0)
            return r < 0 ? -1 : 1;
        return size_ < other.size_ ? -1 : size_ > other.size_ ? 1 : 0;
    }

    [[nodiscard]] constexpr int compare(size_type pos, size_type count,
        self_type other) const
    {
        return substr(pos, count).compare(other);
    }

    [[nodiscard]] constexpr int compare(size_type pos1, size_type count1,
        self_type other, size_type pos2, size_type count2) const
    {
        return substr(pos1, count1).compare(other.substr(pos2, count2));
    }

    [[nodiscard]] constexpr int compare(const_pointer s) const
    {
        return compare(self_type(s));
    }

    [[nodiscard]] constexpr bool starts_with(self_type prefix) const noexcept
    {
        return size_ >= prefix.size_ &&
            Traits::compare(data_, prefix.data_, prefix.size_) == 0;
    }

    [[nodiscard]] constexpr bool starts_with(value_type c) const noexcept
    {
        return size_ != 0 && Traits::eq(data_[0], c);
    }

    [[nodiscard]] constexpr bool starts_with(const_pointer s) const
    {
        return starts_with(self_type(s));
    }

    [[nodiscard]] constexpr bool ends_with(self_type suffix) const noexcept
    {
        return size_ >= suffix.size_ &&
            Traits::compare(data_ + size_ - suffix.size_,
                suffix.data_, suffix.size_) == 0;
    }

    [[nodiscard]] constexpr bool ends_with(value_type c) const noexcept
    {
        return size_ != 0 && Traits::eq(data_[size_ - 1], c);
    }

    [[nodiscard]] constexpr bool ends_with(const_pointer s) const
    {
        return ends_with(self_type(s));
    }

    [[nodiscard]] constexpr bool contains(self_type other) const noexcept
    {
        return find(other) != npos;
    }

    [[nodiscard]] constexpr bool contains(value_type c) const noexcept
    {
        return find(c) != npos;
    }

    [[nodiscard]] constexpr bool contains(const_pointer s) const
    {
        return find(s) != npos;
    }

    // --- search family ---
    [[nodiscard]] constexpr size_type find(self_type needle,
        size_type pos = 0) const noexcept
    {
        if (needle.size_ == 0)
            return pos <= size_ ? pos : npos;
        if (pos > size_ || needle.size_ > size_ - pos)
            return npos;
        const_pointer last_start = data_ + (size_ - needle.size_);
        for (const_pointer it = data_ + pos; it <= last_start;)
        {
            const size_type remain =
                static_cast<size_type>(last_start - it + 1);
            const_pointer hit = Traits::find(it, remain, needle.data_[0]);
            if (hit == nullptr || hit > last_start)
                return npos;
            if (Traits::compare(hit, needle.data_, needle.size_) == 0)
                return static_cast<size_type>(hit - data_);
            it = hit + 1;
        }
        return npos;
    }

    [[nodiscard]] constexpr size_type find(value_type c,
        size_type pos = 0) const noexcept
    {
        if (pos >= size_)
            return npos;
        const_pointer hit = Traits::find(data_ + pos, size_ - pos, c);
        return hit != nullptr ? static_cast<size_type>(hit - data_) : npos;
    }

    [[nodiscard]] constexpr size_type find(const_pointer s,
        size_type pos, size_type count) const noexcept
    {
        return find(self_type(s, count), pos);
    }

    [[nodiscard]] constexpr size_type find(const_pointer s,
        size_type pos = 0) const noexcept
    {
        return find(self_type(s), pos);
    }

    [[nodiscard]] constexpr size_type rfind(self_type needle,
        size_type pos = npos) const noexcept
    {
        if (needle.size_ > size_)
            return npos;
        const size_type last = size_ - needle.size_;
        const size_type start = (pos == npos || pos > last) ? last : pos;
        for (size_type i = start + 1; i-- > 0;)
        {
            if (Traits::compare(data_ + i, needle.data_, needle.size_) == 0)
                return i;
        }
        return npos;
    }

    [[nodiscard]] constexpr size_type rfind(value_type c,
        size_type pos = npos) const noexcept
    {
        if (size_ == 0)
            return npos;
        const size_type last = size_ - 1;
        const size_type start = (pos == npos || pos > last) ? last : pos;
        for (size_type i = start + 1; i-- > 0;)
        {
            if (Traits::eq(data_[i], c))
                return i;
        }
        return npos;
    }

    [[nodiscard]] constexpr size_type rfind(const_pointer s,
        size_type pos, size_type count) const noexcept
    {
        return rfind(self_type(s, count), pos);
    }

    [[nodiscard]] constexpr size_type rfind(const_pointer s,
        size_type pos = npos) const noexcept
    {
        return rfind(self_type(s), pos);
    }

    [[nodiscard]] constexpr size_type find_first_of(self_type set,
        size_type pos = 0) const noexcept
    {
        for (size_type i = pos; i < size_; ++i)
        {
            if (set.find(data_[i]) != npos)
                return i;
        }
        return npos;
    }

    [[nodiscard]] constexpr size_type find_first_of(value_type c,
        size_type pos = 0) const noexcept
    {
        return find(c, pos);
    }

    [[nodiscard]] constexpr size_type find_first_of(const_pointer s,
        size_type pos, size_type count) const noexcept
    {
        return find_first_of(self_type(s, count), pos);
    }

    [[nodiscard]] constexpr size_type find_first_of(const_pointer s,
        size_type pos = 0) const noexcept
    {
        return find_first_of(self_type(s), pos);
    }

    [[nodiscard]] constexpr size_type find_last_of(self_type set,
        size_type pos = npos) const noexcept
    {
        if (size_ == 0)
            return npos;
        const size_type last = size_ - 1;
        const size_type start = (pos == npos || pos > last) ? last : pos;
        for (size_type i = start + 1; i-- > 0;)
        {
            if (set.find(data_[i]) != npos)
                return i;
        }
        return npos;
    }

    [[nodiscard]] constexpr size_type find_last_of(value_type c,
        size_type pos = npos) const noexcept
    {
        return rfind(c, pos);
    }

    [[nodiscard]] constexpr size_type find_last_of(const_pointer s,
        size_type pos, size_type count) const noexcept
    {
        return find_last_of(self_type(s, count), pos);
    }

    [[nodiscard]] constexpr size_type find_last_of(const_pointer s,
        size_type pos = npos) const noexcept
    {
        return find_last_of(self_type(s), pos);
    }

    [[nodiscard]] constexpr size_type find_first_not_of(self_type set,
        size_type pos = 0) const noexcept
    {
        for (size_type i = pos; i < size_; ++i)
        {
            if (set.find(data_[i]) == npos)
                return i;
        }
        return npos;
    }

    [[nodiscard]] constexpr size_type find_first_not_of(value_type c,
        size_type pos = 0) const noexcept
    {
        for (size_type i = pos; i < size_; ++i)
        {
            if (!Traits::eq(data_[i], c))
                return i;
        }
        return npos;
    }

    [[nodiscard]] constexpr size_type find_first_not_of(const_pointer s,
        size_type pos, size_type count) const noexcept
    {
        return find_first_not_of(self_type(s, count), pos);
    }

    [[nodiscard]] constexpr size_type find_first_not_of(const_pointer s,
        size_type pos = 0) const noexcept
    {
        return find_first_not_of(self_type(s), pos);
    }

    [[nodiscard]] constexpr size_type find_last_not_of(self_type set,
        size_type pos = npos) const noexcept
    {
        if (size_ == 0)
            return npos;
        const size_type last = size_ - 1;
        const size_type start = (pos == npos || pos > last) ? last : pos;
        for (size_type i = start + 1; i-- > 0;)
        {
            if (set.find(data_[i]) == npos)
                return i;
        }
        return npos;
    }

    [[nodiscard]] constexpr size_type find_last_not_of(value_type c,
        size_type pos = npos) const noexcept
    {
        if (size_ == 0)
            return npos;
        const size_type last = size_ - 1;
        const size_type start = (pos == npos || pos > last) ? last : pos;
        for (size_type i = start + 1; i-- > 0;)
        {
            if (!Traits::eq(data_[i], c))
                return i;
        }
        return npos;
    }

    [[nodiscard]] constexpr size_type find_last_not_of(const_pointer s,
        size_type pos, size_type count) const noexcept
    {
        return find_last_not_of(self_type(s, count), pos);
    }

    [[nodiscard]] constexpr size_type find_last_not_of(const_pointer s,
        size_type pos = npos) const noexcept
    {
        return find_last_not_of(self_type(s), pos);
    }

private:
    const_pointer data_;
    size_type size_;
};

// ---------------------------------------------------------------------
// Comparison operators (== and <=> with the "sufficient additional
// overloads" against plain C strings, both directions).
// ---------------------------------------------------------------------

template <typename CharT, typename Traits>
constexpr bool operator==(basic_cppString_view<CharT, Traits> a,
    basic_cppString_view<CharT, Traits> b) noexcept
{
    return a.compare(b) == 0;
}

template <typename CharT, typename Traits>
constexpr std::strong_ordering operator<=>(basic_cppString_view<CharT, Traits> a,
    basic_cppString_view<CharT, Traits> b) noexcept
{
    const int r = a.compare(b);
    return r < 0 ? std::strong_ordering::less :
        r > 0 ? std::strong_ordering::greater :
        std::strong_ordering::equal;
}

template <typename CharT, typename Traits>
constexpr bool operator==(basic_cppString_view<CharT, Traits> a,
    const CharT* b) noexcept
{
    return a == basic_cppString_view<CharT, Traits>(b);
}

template <typename CharT, typename Traits>
constexpr bool operator==(const CharT* a,
    basic_cppString_view<CharT, Traits> b) noexcept
{
    return basic_cppString_view<CharT, Traits>(a) == b;
}

template <typename CharT, typename Traits>
constexpr std::strong_ordering operator<=>(basic_cppString_view<CharT, Traits> a,
    const CharT* b) noexcept
{
    return a <=> basic_cppString_view<CharT, Traits>(b);
}

template <typename CharT, typename Traits>
constexpr std::strong_ordering operator<=>(const CharT* a,
    basic_cppString_view<CharT, Traits> b) noexcept
{
    return basic_cppString_view<CharT, Traits>(a) <=> b;
}

// ---------------------------------------------------------------------
// Free swap.
// ---------------------------------------------------------------------

template <typename CharT, typename Traits>
constexpr void swap(basic_cppString_view<CharT, Traits>& a,
    basic_cppString_view<CharT, Traits>& b) noexcept
{
    a.swap(b);
}

// ---------------------------------------------------------------------
// Character-type aliases mirroring the core-class alias family.
// ---------------------------------------------------------------------

using cppString_view   = basic_cppString_view<char>;
using wcppString_view  = basic_cppString_view<wchar_t>;
using u8cppString_view  = basic_cppString_view<char8_t>;
using u16cppString_view = basic_cppString_view<char16_t>;
using u32cppString_view = basic_cppString_view<char32_t>;

// ---------------------------------------------------------------------
// User-defined literals: "text"_csv etc., in the style of std's
// string_view_literals ("sv").
// ---------------------------------------------------------------------

inline namespace string_view_literals
{
    [[nodiscard]] constexpr cppString_view operator""_csv(
        const char* s, std::size_t n) noexcept
    {
        return cppString_view(s, n);
    }

    [[nodiscard]] constexpr wcppString_view operator""_csv(
        const wchar_t* s, std::size_t n) noexcept
    {
        return wcppString_view(s, n);
    }

    [[nodiscard]] constexpr u8cppString_view operator""_csv(
        const char8_t* s, std::size_t n) noexcept
    {
        return u8cppString_view(s, n);
    }

    [[nodiscard]] constexpr u16cppString_view operator""_csv(
        const char16_t* s, std::size_t n) noexcept
    {
        return u16cppString_view(s, n);
    }

    [[nodiscard]] constexpr u32cppString_view operator""_csv(
        const char32_t* s, std::size_t n) noexcept
    {
        return u32cppString_view(s, n);
    }
}

} // namespace cppstr

// ---------------------------------------------------------------------
// std specialisations: hash and formatter.
// ---------------------------------------------------------------------

template <typename CharT, typename Traits>
struct std::hash<cppstr::basic_cppString_view<CharT, Traits>>
{
    [[nodiscard]] std::size_t operator()(
        const cppstr::basic_cppString_view<CharT, Traits>& v) const noexcept
    {
        return std::hash<std::basic_string_view<CharT, Traits>>{}(
            std::basic_string_view<CharT, Traits>(v.data(), v.size()));
    }
};

template <typename CharT, typename Traits>
struct std::formatter<cppstr::basic_cppString_view<CharT, Traits>, CharT>
    : std::formatter<std::basic_string_view<CharT, Traits>, CharT>
{
    template <typename FormatContext>
    typename FormatContext::iterator format(
        const cppstr::basic_cppString_view<CharT, Traits>& v,
        FormatContext& ctx) const
    {
        return std::formatter<std::basic_string_view<CharT, Traits>, CharT>::format(
            std::basic_string_view<CharT, Traits>(v.data(), v.size()), ctx);
    }
};

#endif // CPPSTRING_STRING_VIEW_H_
