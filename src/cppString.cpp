// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_

#include "cppString.h"
#include "utf8.h"
#include <Windows.h>

CESL::String_Error::String_Error(const StdString& msg)             : message(msg) {}
CESL::String_Error::String_Error(const char* msg)                    : message(msg ? msg : "The string has errors.") {}
[[nodiscard]] const char* CESL::String_Error::what()                 const noexcept { return message.c_str(); }

CESL::Index_Out_Of_Range::Index_Out_Of_Range(const StdString& msg) : String_Error(msg) {}
CESL::Index_Out_Of_Range::Index_Out_Of_Range(const char* msg)        : String_Error(msg ? msg : "Index out of string range.") {}

CESL::Empty_String::Empty_String(const StdString& msg)             : String_Error(msg) {}
CESL::Empty_String::Empty_String(const char* msg)                    : String_Error(msg ? msg : "Empty string.") {}

CESL::Invalid_Operation::Invalid_Operation(const StdString& msg)   : String_Error(msg) {}
CESL::Invalid_Operation::Invalid_Operation(const char* msg)          : String_Error(msg ? msg : "Invalid Operation.") {}

CESL::Invalid_Conversion::Invalid_Conversion(const StdString& msg)      : String_Error(msg) {}
CESL::Invalid_Conversion::Invalid_Conversion(const char* msg)        : String_Error(msg ? msg : "Invalid Conversion.") {}

CESL::Invalid_Argument::Invalid_Argument(const StdString& msg)          : String_Error(msg) {}
CESL::Invalid_Argument::Invalid_Argument(const char* msg)            : String_Error(msg ? msg : "Invalid Argument.") {}

CESL::basic_String<char>::basic_String() {}
CESL::basic_String<char>::basic_String(const StdString& _data)           : m_data(_data) {}
CESL::basic_String<char>::basic_String(StdString&& _data)                : m_data(std::move(_data)) {}
CESL::basic_String<char>::basic_String(const char* _data)                  : m_data(_data) {}
CESL::basic_String<char>::basic_String(char _ch)                           : m_data(1, _ch) {}
CESL::basic_String<char>::basic_String(size_type _count, char _ch)         : m_data(_count, _ch) {}
CESL::basic_String<char>::basic_String(std::initializer_list<char> _data)
{
    for (auto& c : _data)
    {
        m_data += c;
    }
}
CESL::basic_String<char>::basic_String(std::vector<char> _data)
{
    for (auto& c : _data)
    {
        m_data += c;
    }
}
CESL::basic_String<char>::basic_String(std::set<char> _data)
{
	for (auto& c : _data)
	{
		m_data += c;
	}
}
CESL::basic_String<char>::basic_String(const String& _data)           : m_data(_data.m_data) {}
CESL::basic_String<char>::basic_String(const char* _data, size_type _size)
{
	if (_data != nullptr)
		m_data.assign(_data, _size);
}

CESL::basic_String<char> CESL::basic_String<char>::create_from_this()                       const { return CESL::basic_String<char>(m_data); }

CESL::basic_String<char>& CESL::basic_String<char>::operator=(const StdString& _data)     { m_data = _data; return *this; }
CESL::basic_String<char>& CESL::basic_String<char>::operator=(StdString&& _data) noexcept { m_data = std::move(_data); return *this; }
CESL::basic_String<char>& CESL::basic_String<char>::operator=(const char* _data)            { m_data = (_data ? _data : ""); return *this; }

const StdString& CESL::basic_String<char>::s_str() const& noexcept { return m_data; }
StdString&& CESL::basic_String<char>::s_str() &&   noexcept { return std::move(m_data); }
const char* CESL::basic_String<char>::c_str()   const noexcept { return m_data.c_str(); }
const char* CESL::basic_String<char>::data()    const noexcept { return m_data.data(); }
char* CESL::basic_String<char>::data()          noexcept { return &m_data[0]; }
StdString CESL::basic_String<char>::operator*()    const { return m_data; }
StdString& CESL::basic_String<char>::get_changable_string()   { return m_data; }

CESL::basic_String<char>::operator std::string()     const& { return m_data; }
CESL::basic_String<char>::operator std::string() &&  { return std::move(m_data); }
CESL::basic_String<char>::operator const char* ()    const { return c_str(); }
CESL::basic_String<char>::operator bool()            const { return !empty(); }

bool CESL::basic_String<char>::empty()                          const noexcept { return m_data.empty(); }
CESL::basic_String<char>::size_type CESL::basic_String<char>::size()      const noexcept { return m_data.size(); }
CESL::basic_String<char>::size_type CESL::basic_String<char>::length()    const noexcept { return m_data.length(); }
CESL::basic_String<char>::size_type CESL::basic_String<char>::capacity()  const noexcept { return m_data.capacity(); }
void CESL::basic_String<char>::reserve(size_type new_cap)       { m_data.reserve(new_cap); }
void CESL::basic_String<char>::shrink_to_fit()                  { m_data.shrink_to_fit(); }

void CESL::basic_String<char>::clear()                                                            noexcept { m_data.clear(); }

CESL::basic_String<char>& CESL::basic_String<char>::insert(pos_type pos, const String& str)
{
	if (pos > m_data.size())
		throw CESL::Index_Out_Of_Range("Index out of range in insert.");

	m_data.insert(pos, str.m_data);
	return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::insert(pos_type pos, const StdString& str)
{
	if (pos > m_data.size())
		throw CESL::Index_Out_Of_Range("Index out of range in insert.");

	m_data.insert(pos, str);
	return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::insert(pos_type pos, const char* str)
{
	if (pos > m_data.size())
		throw CESL::Index_Out_Of_Range("Index out of range in insert.");

	m_data.insert(pos, str ? str : "");
	return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::insert(pos_type pos, char ch)
{
	if (pos > m_data.size())
		throw CESL::Index_Out_Of_Range("Index out of range in insert.");

	m_data.insert(pos, 1, ch);
	return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::erase(pos_type pos, pos_type count)
{
	if (pos > m_data.size())
		throw CESL::Index_Out_Of_Range("Index out of range in erase.");

	m_data.erase(pos, count);
	return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::assign(const String& str)
{
	m_data = str.m_data;
	return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::assign(const StdString& str)
{
	m_data = str;
	return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::assign(const char* str)
{
	m_data = (str ? str : "");
	return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::assign(pos_type count, char ch)
{
	m_data.assign(count, ch);
	return *this;
}

void CESL::basic_String<char>::resize(size_type count)
{
	m_data.resize(count);
}

void CESL::basic_String<char>::resize(size_type count, char fill)
{
	m_data.resize(count, fill);
}

int CESL::basic_String<char>::compare(const String& rhs) const
{
	return m_data.compare(rhs.m_data);
}

int CESL::basic_String<char>::compare(const StdString& rhs) const
{
	return m_data.compare(rhs);
}

int CESL::basic_String<char>::compare(const char* rhs) const
{
	return m_data.compare(rhs ? rhs : "");
}

CESL::basic_String<char>::pos_type CESL::basic_String<char>::rfind(const String& s, pos_type pos) const noexcept
{
	return m_data.rfind(s.m_data, pos);
}

CESL::basic_String<char>::pos_type CESL::basic_String<char>::rfind(const char* s, pos_type pos) const noexcept
{
	return m_data.rfind(s ? s : "", pos);
}

CESL::basic_String<char>::pos_type CESL::basic_String<char>::rfind(char ch, pos_type pos) const noexcept
{
	return m_data.rfind(ch, pos);
}

CESL::basic_String<char>& CESL::basic_String<char>::append(const StdString& s)                            { m_data.append(s); return *this; }
CESL::basic_String<char>& CESL::basic_String<char>::append(const char* s, CESL::basic_String<char>::size_type count)  { m_data.append(s, count); return *this; }
CESL::basic_String<char>& CESL::basic_String<char>::append(const char* s)                                   { m_data.append(s); return *this; }
CESL::basic_String<char>& CESL::basic_String<char>::append(CESL::basic_String<char>::size_type count, char ch)        { m_data.append(count, ch); return *this; }

CESL::basic_String<char>& CESL::basic_String<char>::operator+=(const String& rhs)   { m_data += rhs.m_data; return *this; }
CESL::basic_String<char>& CESL::basic_String<char>::operator+=(const StdString& rhs)  { m_data += rhs; return *this; }
CESL::basic_String<char>& CESL::basic_String<char>::operator+=(const char* rhs)         { m_data += rhs; return *this; }
CESL::basic_String<char>& CESL::basic_String<char>::operator+=(char ch)                 { m_data += ch; return *this; }

CESL::basic_String<char> CESL::basic_String<char>::operator+(const String& rhs) const { return String(m_data + rhs.m_data); }
CESL::basic_String<char> CESL::basic_String<char>::operator+(const StdString& rhs) const { return String(m_data + rhs); }
CESL::basic_String<char> CESL::basic_String<char>::operator+(const char* rhs) const { return String(m_data + (rhs ? rhs : "")); }
CESL::basic_String<char> CESL::basic_String<char>::operator+(char rhs) const { return String(m_data + rhs); }

CESL::basic_String<char> CESL::operator+(const char* lhs, const CESL::basic_String<char>& rhs) { return CESL::basic_String<char>((lhs ? lhs : "") + rhs.s_str()); }
CESL::basic_String<char> CESL::operator+(const StdString& lhs, const CESL::basic_String<char>& rhs) { return CESL::basic_String<char>(lhs + rhs.s_str()); }
CESL::basic_String<char> CESL::operator+(char lhs, const CESL::basic_String<char>& rhs) { return CESL::basic_String<char>(StdString(1, lhs) + rhs.s_str()); }

CESL::basic_String<char> CESL::basic_String<char>::operator*(CESL::basic_String<char>::size_type n) const
{
    StdString _Data{};

	for (size_type i = 0; i < n; ++i)
	{
		_Data += m_data;
	}

    return String(_Data);
}

CESL::basic_String<char>& CESL::basic_String<char>::operator*=(CESL::basic_String<char>::size_type n)
{
	if (n == 0)
	{
		m_data.clear();
		return *this;
	}

	const StdString base = m_data;
	for (size_type i = 1; i < n; ++i)
	{
		m_data += base;
	}
	return *this;
}

CESL::basic_String<char> CESL::basic_String<char>::operator-(size_type n) const
{
	String result = substr(n);

	return result;
}

CESL::basic_String<char>& CESL::basic_String<char>::operator-=(size_type n)
{
	if (n > m_data.size())
		throw CESL::Index_Out_Of_Range("Index out of range in operator-=.");

	if (n == m_data.size())
	{
		m_data.clear();
		return *this;
	}

	if (n == 0)
		return *this;

	if (n < 0)
		throw CESL::Invalid_Argument("Negative value is not allowed in operator-=.");

	if (m_data.empty())
		throw CESL::Empty_String("Cannot perform operator-= on an empty string.");

	m_data.resize(m_data.size() - n);

	return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::operator--()
{
	if (m_data.empty())
		throw CESL::Empty_String("Cannot perform operator-- on an empty string.");

	if (m_data.size() == 1)
	{
		m_data.clear();
		return *this;
	}

	m_data.resize(m_data.size() - 1);

	return *this;
}

CESL::basic_String<char> CESL::basic_String<char>::operator&(const CESL::basic_String<char>& rhs) const
{
    CESL::basic_String<char> result{ *this };
    CESL::basic_String<char>::size_type min_size = (std::min)(result.m_data.size(), rhs.m_data.size());
    for (CESL::basic_String<char>::size_type i = 0; i < min_size; ++i) {
        result.m_data[i] &= rhs.m_data[i];
    }
    return result;
}
CESL::basic_String<char> CESL::basic_String<char>::operator&(const StdString& rhs) const
{
    CESL::basic_String<char> result{ *this };
    CESL::basic_String<char>::size_type min_size = (std::min)(result.m_data.size(), rhs.size());
    for (CESL::basic_String<char>::size_type i = 0; i < min_size; ++i) {
        result.m_data[i] &= rhs[i];
    }
    return result;
}
CESL::basic_String<char> CESL::basic_String<char>::operator&(const char* rhs) const
{
    CESL::basic_String<char> result{ *this };
    CESL::basic_String<char>::size_type rhs_len = std::strlen(rhs);
    CESL::basic_String<char>::size_type min_size = (std::min)(result.m_data.size(), rhs_len);
    for (CESL::basic_String<char>::size_type i = 0; i < min_size; ++i) {
        result.m_data[i] &= rhs[i];
    }
    return result;
}

CESL::basic_String<char> CESL::basic_String<char>::operator|(const CESL::basic_String<char>& rhs) const
{
    CESL::basic_String<char> result{ *this };
    CESL::basic_String<char>::size_type min_size = (std::min)(result.m_data.size(), rhs.m_data.size());
    for (CESL::basic_String<char>::size_type i = 0; i < min_size; ++i) {
        result.m_data[i] |= rhs.m_data[i];
    }
    return result;
}

CESL::basic_String<char> CESL::basic_String<char>::operator|(const StdString& rhs) const
{
    CESL::basic_String<char> result{ *this };
    CESL::basic_String<char>::size_type min_size = (std::min)(result.m_data.size(), rhs.size());
    for (CESL::basic_String<char>::size_type i = 0; i < min_size; ++i) {
        result.m_data[i] |= rhs[i];
    }
    return result;
}

CESL::basic_String<char> CESL::basic_String<char>::operator|(const char* rhs) const
{
    CESL::basic_String<char> result{ *this };
    CESL::basic_String<char>::size_type rhs_len = std::strlen(rhs);
    CESL::basic_String<char>::size_type min_size = (std::min)(result.m_data.size(), rhs_len);
    for (CESL::basic_String<char>::size_type i = 0; i < min_size; ++i) {
        result.m_data[i] |= rhs[i];
    }
    return result;
}


CESL::basic_String<char> CESL::basic_String<char>::operator^(const CESL::basic_String<char>& rhs) const
{
    CESL::basic_String<char> result{ *this };
    CESL::basic_String<char>::size_type min_size = (std::min)(result.m_data.size(), rhs.m_data.size());
    for (CESL::basic_String<char>::size_type i = 0; i < min_size; ++i) {
        result.m_data[i] ^= rhs.m_data[i];
    }
    return result;
}

CESL::basic_String<char> CESL::basic_String<char>::operator^(const StdString& rhs) const
{
    CESL::basic_String<char> result{ *this };
    CESL::basic_String<char>::size_type min_size = (std::min)(result.m_data.size(), rhs.size());
    for (CESL::basic_String<char>::size_type i = 0; i < min_size; ++i) {
        result.m_data[i] ^= rhs[i];
    }
    return result;
}

CESL::basic_String<char> CESL::basic_String<char>::operator^(const char* rhs) const
{
    CESL::basic_String<char> result{ *this };
    CESL::basic_String<char>::size_type rhs_len = std::strlen(rhs);
    CESL::basic_String<char>::size_type min_size = (std::min)(result.m_data.size(), rhs_len);
    for (CESL::basic_String<char>::size_type i = 0; i < min_size; ++i) {
        result.m_data[i] ^= rhs[i];
    }
    return result;
}

CESL::basic_String<char>& CESL::basic_String<char>::operator&=(const CESL::basic_String<char>& rhs)
{
    CESL::basic_String<char>::size_type min_size = (std::min)(this->m_data.size(), rhs.m_data.size());
    for (CESL::basic_String<char>::size_type i = 0; i < min_size; ++i) {
        m_data[i] &= rhs.m_data[i];
    }
    return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::operator|=(const CESL::basic_String<char>& rhs)
{
    CESL::basic_String<char>::size_type min_size = (std::min)(this->m_data.size(), rhs.m_data.size());
    for (CESL::basic_String<char>::size_type i = 0; i < min_size; ++i) {
        m_data[i] |= rhs.m_data[i];
    }
    return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::operator^=(const CESL::basic_String<char>& rhs)
{
    CESL::basic_String<char>::size_type min_size = (std::min)(this->m_data.size(), rhs.m_data.size());
    for (CESL::basic_String<char>::size_type i = 0; i < min_size; ++i) {
        m_data[i] ^= rhs.m_data[i];
    }
    return *this;
}

 char& CESL::basic_String<char>::operator[](CESL::basic_String<char>::size_type pos) 
{
	if (pos >= m_data.size())
		throw CESL::Index_Out_Of_Range("Index out of range in operator[].");

    return m_data[pos]; 
}
 const char& CESL::basic_String<char>::operator[](CESL::basic_String<char>::size_type pos) const 
{
	if (pos >= m_data.size())
		throw CESL::Index_Out_Of_Range("Index out of range in operator[].");

    return m_data[pos]; 
}

char& CESL::basic_String<char>::at(CESL::basic_String<char>::size_type pos)
{
    if (pos >= m_data.size())
        throw CESL::Index_Out_Of_Range("Index out of range in String::at.");
    return m_data.at(pos);
}
const char& CESL::basic_String<char>::at(CESL::basic_String<char>::size_type pos) const
{
    if (pos >= m_data.size())
        throw CESL::Index_Out_Of_Range("Index out of range in String::at.");
    return m_data.at(pos);
}

char& CESL::basic_String<char>::front() { return m_data.front(); }
const char& CESL::basic_String<char>::front() const { return m_data.front(); }
char& CESL::basic_String<char>::back() { return m_data.back(); }
const char& CESL::basic_String<char>::back() const { return m_data.back(); }

CESL::basic_String<char>::iterator CESL::basic_String<char>::begin()                   noexcept { return m_data.begin(); }
CESL::basic_String<char>::const_iterator CESL::basic_String<char>::begin()             const noexcept { return m_data.begin(); }
CESL::basic_String<char>::const_iterator CESL::basic_String<char>::cbegin()            const noexcept { return m_data.cbegin(); }
CESL::basic_String<char>::iterator CESL::basic_String<char>::end()                     noexcept { return m_data.end(); }
CESL::basic_String<char>::const_iterator CESL::basic_String<char>::end()               const noexcept { return m_data.end(); }
CESL::basic_String<char>::const_iterator CESL::basic_String<char>::cend()              const noexcept { return m_data.cend(); }
CESL::basic_String<char>::reverse_iterator CESL::basic_String<char>::rbegin()          noexcept { return m_data.rbegin(); }
CESL::basic_String<char>::const_reverse_iterator CESL::basic_String<char>::rbegin()    const noexcept { return m_data.rbegin(); }
CESL::basic_String<char>::const_reverse_iterator CESL::basic_String<char>::crbegin()   const noexcept { return m_data.crbegin(); }
CESL::basic_String<char>::reverse_iterator CESL::basic_String<char>::rend()            noexcept { return m_data.rend(); }
CESL::basic_String<char>::const_reverse_iterator CESL::basic_String<char>::rend()      const noexcept { return m_data.rend(); }
CESL::basic_String<char>::const_reverse_iterator CESL::basic_String<char>::crend()     const noexcept { return m_data.crend(); }


CESL::basic_String<char> CESL::basic_String<char>::substr(
    CESL::basic_String<char>::pos_type pos,
    CESL::basic_String<char>::pos_type count
) const
{
    if (pos > m_data.size())
        throw CESL::Index_Out_Of_Range("Start index out of range in String::substr.");
    return CESL::basic_String<char>(m_data.substr(pos, count));
}

CESL::basic_String<char> CESL::basic_String<char>::substr_between(
    CESL::basic_String<char>::pos_type start_pos,
    CESL::basic_String<char>::pos_type end_pos,
    CESL::basic_String<char>::pos_type count
) const 
{
    using pos_t = CESL::basic_String<char>::pos_type;
    const pos_t data_len = m_data.size();

    if (start_pos > data_len || end_pos > data_len || start_pos > end_pos)
        throw CESL::Index_Out_Of_Range("Range out of bounds in String::substr_between.");

    if (data_len == 0 || start_pos == end_pos)
        return CESL::basic_String<char>{};

    const pos_t limit = end_pos - start_pos;
    const pos_t take_len = (count == npos || count > limit) ? limit : count;

    if (take_len == 0)
        return CESL::basic_String<char>{};

    return CESL::basic_String<char>(m_data.substr(start_pos, take_len));
}

CESL::basic_String<char>::pos_type CESL::basic_String<char>::find(const CESL::basic_String<char>& s, CESL::basic_String<char>::pos_type pos) const noexcept
{
    return m_data.find(s.m_data, pos);
}

CESL::basic_String<char>::pos_type CESL::basic_String<char>::find(const char* s, CESL::basic_String<char>::pos_type pos)           const noexcept
{
    return m_data.find(s, pos);
}

CESL::basic_String<char>::pos_type CESL::basic_String<char>::find(char ch, CESL::basic_String<char>::pos_type pos)                 const noexcept
{
    return m_data.find(ch, pos);
}

 CESL::basic_String<char>& CESL::basic_String<char>::replace(pos_type pos, pos_type count, const String& str)
{
	CESL::basic_String<char>::size_type data_len = m_data.size();
	if (pos > data_len)
		throw CESL::Index_Out_Of_Range("Index out of range in replace.");

	m_data.replace(pos, count, str.m_data);

	return *this;
}

 CESL::basic_String<char>& CESL::basic_String<char>::replace(pos_type pos, pos_type count, const char* s)
{
	CESL::basic_String<char>::size_type data_len = m_data.size();

	if (pos > data_len)
		throw CESL::Index_Out_Of_Range("Index out of range in replace.");

	m_data.replace(pos, count, s);

	return *this;
}

 CESL::basic_String<char>& CESL::basic_String<char>::replace(pos_type pos, pos_type count, const StdString& str)
{
	CESL::basic_String<char>::size_type data_len = m_data.size();

	if (pos > data_len)
		throw CESL::Index_Out_Of_Range("Index out of range in replace.");

	m_data.replace(pos, count, str);

	return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::toUpper()
{
    std::transform(
        m_data.begin(),
        m_data.end(),
        m_data.begin(),
        [](unsigned char c) { return std::toupper(c); }
    );

    return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::toLower()
{
	std::transform(
		m_data.begin(),
		m_data.end(),
		m_data.begin(),
		[](unsigned char c) { return std::tolower(c); }
	);

	return *this;
}

CESL::basic_String<char> CESL::basic_String<char>::copyUpper() const
{
	CESL::basic_String<char> result{ *this };
    result.toUpper();

    return result;
}

CESL::basic_String<char> CESL::basic_String<char>::copyLower() const
{
	CESL::basic_String<char> result{ *this };
	result.toLower();

    return result;
}

CESL::basic_String<char>& CESL::basic_String<char>::trimLeft()
{
	m_data.erase(
        m_data.begin(),
        std::find_if(
            m_data.begin(),
            m_data.end(),
            [](unsigned char ch) { return !std::isspace(ch); }
        )
    );

	return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::trimRight()
{
    m_data.erase(
        std::find_if(
            m_data.rbegin(),
            m_data.rend(),
            [](unsigned char ch) { return !std::isspace(ch); }
        ).base(),
        m_data.end()
    );
    return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::trim()
{
	trimLeft();
	trimRight();
	return *this;
}

CESL::basic_String<char>& CESL::basic_String<char>::trim(char ch)
{
	m_data.erase(
		m_data.begin(),
		std::find_if(
			m_data.begin(),
			m_data.end(),
			[ch](unsigned char c) { return c != ch; }
		)
	);

	m_data.erase(
		std::find_if(
			m_data.rbegin(),
			m_data.rend(),
			[ch](unsigned char c) { return c != ch; }
		).base(),
		m_data.end()
	);

    return *this;
}



CESL::basic_String<char> CESL::basic_String<char>::copyTrim() const
{
    CESL::basic_String<char> result{ *this };
    result.trim();

    return result;
}

CESL::basic_String<char> CESL::basic_String<char>::copyTrim(char ch) const
{
    CESL::basic_String<char> result{ *this };
    result.trim(ch);

    return result;
}

 CESL::basic_String<char>& CESL::basic_String<char>::replaceAll(const String& from, const String& to)
{
	if (from.m_data.empty())
		throw CESL::Invalid_Argument("The 'from' string cannot be empty in replaceAll.");

	if (from.m_data == to.m_data)
		return *this;

	// Single-pass rebuild: the previous in-place find/replace loop shifted
	// the whole tail on every match (O(n^2)); building the result once is
	// linear (10.0.0 optimisation).
	StdString result;
	result.reserve(m_data.size());

	pos_type search_from = 0;
	for (;;)
	{
		const pos_type hit = m_data.find(from.m_data, search_from);
		if (hit == CESL::basic_String<char>::npos)
		{
			result.append(m_data, search_from, StdString::npos);
			break;
		}
		result.append(m_data, search_from, hit - search_from);
		result += to.m_data;
		search_from = hit + from.m_data.length();
	}

	m_data = std::move(result);
    return *this;
}

CESL::basic_String<char> CESL::basic_String<char>::copyReplaceAll(const String& from, const String& to)
{
	CESL::basic_String<char> result{ *this };
	result.replaceAll(from, to);

    return result;
}

 bool CESL::basic_String<char>::startsWith(const String& prefix) const
{
	if (prefix.length() > m_data.length())
		return false;

	return m_data.compare(0, prefix.length(), prefix.m_data) == 0;
}

 bool CESL::basic_String<char>::startsWith(const char* prefix) const
{
	if (prefix == nullptr)
		throw CESL::Invalid_Argument("The prefix string cannot be null in startsWith.");
	size_type prefix_length = std::strlen(prefix);
	if (prefix_length > m_data.length())
		return false;
	return m_data.compare(0, prefix_length, prefix) == 0;
}

 bool CESL::basic_String<char>::startsWith(const StdString& prefix) const
{
	if (prefix.length() > m_data.length())
		return false;
	return m_data.compare(0, prefix.length(), prefix) == 0;
}

 bool CESL::basic_String<char>::startsWith(char ch) const
{
	if (m_data.empty())
		return false;
	return m_data[0] == ch;
}

 bool CESL::basic_String<char>::endsWith(const String& suffix) const
{
	if (suffix.length() > m_data.length())
		return false;

	return m_data.compare(m_data.length() - suffix.length(), suffix.length(), suffix.m_data) == 0;
}

bool CESL::basic_String<char>::endsWith(const char* suffix) const
{
	if (suffix == nullptr)
		throw CESL::Invalid_Argument("The suffix string cannot be null in endsWith.");
	size_type suffix_length = std::strlen(suffix);
	if (suffix_length > m_data.length())
		return false;
	return m_data.compare(m_data.length() - suffix_length, suffix_length, suffix) == 0;
}

 bool CESL::basic_String<char>::endsWith(const StdString& suffix) const
{
	if (suffix.length() > m_data.length())
		return false;
	return m_data.compare(m_data.length() - suffix.length(), suffix.length(), suffix) == 0;

}

 bool CESL::basic_String<char>::endsWith(char ch) const
{
	if (m_data.empty())
		return false;
	return m_data[m_data.length() - 1] == ch;
}

bool CESL::basic_String<char>::contains(const String& substring) const
{
	return m_data.find(substring.m_data) != CESL::basic_String<char>::npos;
}

bool CESL::basic_String<char>::contains(const char* substring) const
{
	return m_data.find(substring) != CESL::basic_String<char>::npos;
}

bool CESL::basic_String<char>::contains(const StdString& substring) const
{
    return m_data.find(substring) != CESL::basic_String<char>::npos;
}

bool CESL::basic_String<char>::contains(char ch) const
{
    return m_data.find(ch) != CESL::basic_String<char>::npos;
}

bool CESL::basic_String<char>::contains(const std::initializer_list<char>& chars) const
{
	return std::any_of(chars.begin(), chars.end(), [this](char ch) {
		return m_data.find(ch) != CESL::basic_String<char>::npos;
		});
}

bool CESL::basic_String<char>::contains(const std::vector<char>& chars) const
{
	return std::any_of(chars.begin(), chars.end(), [this](char ch) {
		return m_data.find(ch) != CESL::basic_String<char>::npos;
		});
}

bool CESL::basic_String<char>::contains(const std::set<char>& chars) const
{
	return std::any_of(chars.begin(), chars.end(), [this](char ch) {
		return m_data.find(ch) != CESL::basic_String<char>::npos;
		});
}

bool CESL::basic_String<char>::contains(const std::initializer_list<StdString>& substrings) const
{
	return std::any_of(substrings.begin(), substrings.end(), [this](const StdString& substring) {
		return m_data.find(substring) != CESL::basic_String<char>::npos;
		});
}

bool CESL::basic_String<char>::contains(const std::vector<StdString>& substrings) const
{
	return std::any_of(substrings.begin(), substrings.end(), [this](const StdString& substring) {
		return m_data.find(substring) != CESL::basic_String<char>::npos;
		});
}

bool CESL::basic_String<char>::contains(const std::set<StdString>& substrings) const
{
	return std::any_of(substrings.begin(), substrings.end(), [this](const StdString& substring) {
		return m_data.find(substring) != CESL::basic_String<char>::npos;
		});
}

bool CESL::basic_String<char>::contains(const std::initializer_list<String>& substrings) const
{
	return std::any_of(substrings.begin(), substrings.end(), [this](const String& substring) {
		return m_data.find(substring.m_data) != CESL::basic_String<char>::npos;
		});
}

bool CESL::basic_String<char>::contains(const std::vector<String>& substrings) const
{
	return std::any_of(substrings.begin(), substrings.end(), [this](const String& substring) {
		return m_data.find(substring.m_data) != CESL::basic_String<char>::npos;
		});
}

bool CESL::basic_String<char>::contains(const std::set<String>& substrings) const
{
	return std::any_of(substrings.begin(), substrings.end(), [this](const String& substring) {
		return m_data.find(substring.m_data) != CESL::basic_String<char>::npos;
		});
}

bool CESL::basic_String<char>::contains(const std::initializer_list<const char*>& substrings) const
{
	return std::any_of(substrings.begin(), substrings.end(), [this](const char* substring) {
		return m_data.find(substring) != CESL::basic_String<char>::npos;
		});
}

bool CESL::basic_String<char>::contains(const std::vector<const char*>& substrings) const
{
	return std::any_of(substrings.begin(), substrings.end(), [this](const char* substring) {
		return m_data.find(substring) != CESL::basic_String<char>::npos;
		});
}

bool CESL::basic_String<char>::contains(const std::set<const char*>& substrings) const
{
	return std::any_of(substrings.begin(), substrings.end(), [this](const char* substring) {
		return m_data.find(substring) != CESL::basic_String<char>::npos;
		});
}

bool CESL::basic_String<char>::contains(const std::initializer_list<StdString_view>& substrings) const
{
	return std::any_of(substrings.begin(), substrings.end(), [this](const StdString_view& substring) {
		return m_data.find(substring) != CESL::basic_String<char>::npos;
		});
}

bool CESL::basic_String<char>::contains(const std::vector<StdString_view>& substrings) const
{
	return std::any_of(substrings.begin(), substrings.end(), [this](const StdString_view& substring) {
		return m_data.find(substring) != CESL::basic_String<char>::npos;
		});
}

bool CESL::basic_String<char>::contains(const std::set<StdString_view>& substrings) const
{
	return std::any_of(substrings.begin(), substrings.end(), [this](const StdString_view& substring) {
		return m_data.find(substring) != CESL::basic_String<char>::npos;
		});
}

void CESL::basic_String<char>::push_back(char c)
{
    m_data.push_back(c);
}

void CESL::basic_String<char>::pop_back()
{
    m_data.pop_back();
}

bool CESL::basic_String<char>::matches(const String& pattern) const
{
    try
    {
        std::regex re{ pattern.s_str() };
        return std::regex_match(m_data, re);
    }
    catch (std::regex_error) { throw CESL::Invalid_Argument("Invalid regex pattern in matches."); }
    catch (std::bad_alloc) { throw CESL::Invalid_Operation("Memory allocation failed during regex matching."); }
    catch (...) { throw CESL::Invalid_Operation("An unknown error occurred during regex matching.");  }
}

bool CESL::basic_String<char>::matches(const char* pattern) const
{
    try
    {
		std::regex re{ pattern };
		return std::regex_match(m_data, re);
    }
	catch (std::regex_error) { throw CESL::Invalid_Argument("Invalid regex pattern in matches."); }
	catch (std::bad_alloc) { throw CESL::Invalid_Operation("Memory allocation failed during regex matching."); }
    catch (...) { throw CESL::Invalid_Operation("An unknown error occurred during regex matching.");}
}

bool CESL::basic_String<char>::matches(const StdString& pattern) const
{
    try
    {
		std::regex re{ pattern };
		return std::regex_match(m_data, re);
	}
    catch (std::regex_error) { throw CESL::Invalid_Argument("Invalid regex pattern in matches."); }
    catch (std::bad_alloc) { throw CESL::Invalid_Operation("Memory allocation failed during regex matching."); }
	catch (...) { throw CESL::Invalid_Operation("An unknown error occurred during regex matching."); }
}

void CESL::basic_String<char>::regexReplace(const String& pattern, const String& replacement)
{
    try
    {
		std::regex re{ pattern.s_str() };
		m_data = std::regex_replace(m_data, re, replacement.s_str());
	}
	catch (std::regex_error) { throw CESL::Invalid_Argument("Invalid regex pattern in regexReplace."); }
	catch (std::bad_alloc) { throw CESL::Invalid_Operation("Memory allocation failed during regex replacement."); }
    catch (...) { throw CESL::Invalid_Operation("An unknown error occurred during regex replacement."); }
}

void CESL::basic_String<char>::regexReplace(const char* pattern, const char* replacement)
{
	try
	{
		std::regex re{ pattern };
		m_data = std::regex_replace(m_data, re, replacement);
	}
	catch (std::regex_error) { throw CESL::Invalid_Argument("Invalid regex pattern in regexReplace."); }
	catch (std::bad_alloc) { throw CESL::Invalid_Operation("Memory allocation failed during regex replacement."); }
	catch (...) { throw CESL::Invalid_Operation("An unknown error occurred during regex replacement."); }
}

void CESL::basic_String<char>::regexReplace(const StdString& pattern, const StdString& replacement)
{
    try
    {
		std::regex re{ pattern };
		m_data = std::regex_replace(m_data, re, replacement);
    }
	catch (std::regex_error) { throw CESL::Invalid_Argument("Invalid regex pattern in regexReplace."); }
	catch (std::bad_alloc) { throw CESL::Invalid_Operation("Memory allocation failed during regex replacement."); }
	catch (...) { throw CESL::Invalid_Operation("An unknown error occurred during regex replacement."); }
}

CESL::basic_String<char>& CESL::basic_String<char>::fromWide(const StdWString& wideStr)
{
	if (wideStr.empty())
	{
		m_data.clear();
		return *this;
	}

	int size_needed = WideCharToMultiByte(CP_UTF8, 0, wideStr.c_str(), (int)wideStr.size(), NULL, 0, NULL, NULL);
	StdString str(size_needed, 0);
	WideCharToMultiByte(CP_UTF8, 0, wideStr.c_str(), (int)wideStr.size(), &str[0], size_needed, NULL, NULL);

	m_data = std::move(str);

	return *this;
}

std::wstring CESL::basic_String<char>::toWide() const
{
	if (m_data.empty())
	{
		return std::wstring{};
	}

	int size_needed = MultiByteToWideChar(CP_UTF8, 0, m_data.c_str(), (int)m_data.size(), NULL, 0);
	std::wstring wideStr(size_needed, 0);
	MultiByteToWideChar(CP_UTF8, 0, m_data.c_str(), (int)m_data.size(), &wideStr[0], size_needed);

	return wideStr;
}

std::vector<CESL::basic_String<char>> CESL::basic_String<char>::split(const String& delimiter) const
{
	if (delimiter.empty())
		throw CESL::Invalid_Argument("Delimiter cannot be empty in split.");

	if (m_data.empty())
		return {};

	if (m_data.find(delimiter.m_data) == CESL::basic_String<char>::npos)
		return { *this }; // Return the whole string if delimiter not found

	std::vector<CESL::basic_String<char>> tokens;
	pos_type start = 0;
	pos_type end = m_data.find(delimiter.m_data);

	while (end != CESL::basic_String<char>::npos) {
		if (end != start) { // Avoid adding empty tokens
			tokens.emplace_back(m_data.substr(start, end - start));
		}

		start = end + delimiter.m_data.length();
		end = m_data.find(delimiter.m_data, start);

		if (start >= m_data.size()) {
			break; // Prevents infinite loop if delimiter is at the end
		}
	}

	if (start < m_data.size()) {
		tokens.emplace_back(m_data.substr(start));
	}

	return tokens;
}

std::vector<CESL::basic_String<char>> CESL::basic_String<char>::split(const char* delimiter) const
{
	if (delimiter == nullptr || *delimiter == '\0')
		throw CESL::Invalid_Argument("Delimiter cannot be null or empty in split.");

	if (m_data.empty())
		return {};

	if (m_data.find(delimiter) == CESL::basic_String<char>::npos)
		return { *this }; // Return the whole string if delimiter not found

	std::vector<CESL::basic_String<char>> tokens;
	pos_type start = 0;
	pos_type end = m_data.find(delimiter);

	while (end != CESL::basic_String<char>::npos) {
		if (end != start) { // Avoid adding empty tokens
			tokens.emplace_back(m_data.substr(start, end - start));
		}
		start = end + std::strlen(delimiter);
		end = m_data.find(delimiter, start);
		if (start >= m_data.size()) {
			break; // Prevents infinite loop if delimiter is at the end
		}
	}

	if (start < m_data.size()) {
		tokens.emplace_back(m_data.substr(start));
	}

	return tokens;
}

std::vector<CESL::basic_String<char>> CESL::basic_String<char>::split(const StdString& delimiter) const
{
	if (delimiter.empty())
		throw CESL::Invalid_Argument("Delimiter cannot be empty in split.");

	if (m_data.empty())
		return {};

	if (m_data.find(delimiter) == CESL::basic_String<char>::npos)
		return { *this }; // Return the whole string if delimiter not found

	std::vector<CESL::basic_String<char>> tokens;
	pos_type start = 0;
	pos_type end = m_data.find(delimiter);

	while (end != CESL::basic_String<char>::npos) {
		if (end != start) { // Avoid adding empty tokens
			tokens.emplace_back(m_data.substr(start, end - start));
		}
		start = end + delimiter.length();
		end = m_data.find(delimiter, start);
		if (start >= m_data.size()) {
			break; // Prevents infinite loop if delimiter is at the end
		}
	}

	if (start < m_data.size()) {
		tokens.emplace_back(m_data.substr(start));
	}

	return tokens;
}

std::vector<CESL::basic_String<char>> CESL::basic_String<char>::split(char delimiter) const
{
	if (m_data.empty())
		return {};

	if (m_data.find(delimiter) == CESL::basic_String<char>::npos)
		return { *this }; // Return the whole string if delimiter not found

	std::vector<CESL::basic_String<char>> tokens;
	pos_type start = 0;
	pos_type end = m_data.find(delimiter);

	while (end != CESL::basic_String<char>::npos) {
		if (end != start) { // Avoid adding empty tokens
			tokens.emplace_back(m_data.substr(start, end - start));
		}
		start = end + 1;
		end = m_data.find(delimiter, start);
		if (start >= m_data.size()) {
			break; // Prevents infinite loop if delimiter is at the end
		}
	}

	if (start < m_data.size()) {
		tokens.emplace_back(m_data.substr(start));
	}

	return tokens;
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::findFirstOf(const String& chars, pos_type pos) const
{
	if (chars.empty())
		return npos;

	if (pos > m_data.size())
		throw CESL::Index_Out_Of_Range("Index out of range in findFirstOf.");

	if (chars.size() == 1)
		return m_data.find(chars[0], pos);

	return m_data.find_first_of(chars.m_data, pos);
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::findFirstOf(const char* chars, pos_type pos) const
{
	if (chars == nullptr || *chars == '\0')
		return npos;

	if (pos > m_data.size())
		throw CESL::Index_Out_Of_Range("Index out of range in findFirstOf.");

	if (std::strlen(chars) == 1)
		return m_data.find(chars[0], pos);

	return m_data.find_first_of(chars, pos);
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::findFirstOf(const StdString& chars, pos_type pos) const
{
	if (chars.empty())
		return npos;

	if (pos > m_data.size())
		throw CESL::Index_Out_Of_Range("Index out of range in findFirstOf.");

	if (chars.size() == 1)
		return m_data.find(chars[0], pos);

	return m_data.find_first_of(chars, pos);
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::findFirstOf(char ch, pos_type pos) const
{
	return m_data.find(ch, pos);
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::findLastOf(const String& chars, pos_type pos) const
{
	if (chars.empty())
		return npos;

	if (pos > m_data.size())
		throw CESL::Index_Out_Of_Range("Index out of range in findLastOf.");

	if (chars.size() == 1)
		return m_data.find_last_of(chars[0], pos);

	return m_data.find_last_of(chars.m_data, pos);
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::findLastOf(const char* chars, pos_type pos) const
{
	if (chars == nullptr || *chars == '\0')
		return npos;

	if (pos > m_data.size())
		throw CESL::Index_Out_Of_Range("Index out of range in findLastOf.");

	if (std::strlen(chars) == 1)
		return m_data.find_last_of(chars[0], pos);

	return m_data.find_last_of(chars, pos);
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::findLastOf(const StdString& chars, pos_type pos) const
{
	if (chars.empty())
		return npos;

	if (pos > m_data.size())
		throw CESL::Index_Out_Of_Range("Index out of range in findLastOf.");

	if (chars.size() == 1)
		return m_data.find_last_of(chars[0], pos);

	return m_data.find_last_of(chars, pos);
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::findLastOf(char ch, pos_type pos) const
{
	return m_data.find_last_of(ch, pos);
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::UTF8Length() const
{
	return CESL::utf8::length(*this);
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::UTF8CharCount() const
{
	return CESL::utf8::length(*this);
}

CESL::basic_String<char> CESL::basic_String<char>::UTF8SubString(size_type start, size_type length) const
{
	return CESL::utf8::sub(*this, start, length);
}

CESL::basic_String<char> CESL::basic_String<char>::UTF8SubString(CESL::basic_String<char>::size_type start) const
{
	return CESL::utf8::sub(*this, start);
}

CESL::basic_String<char> CESL::basic_String<char>::UTF8SubString(size_type start, size_type end, size_type length) const
{
	if (m_data.empty())
		throw CESL::Invalid_Operation("Cannot call UTF8Substring on an empty string.");

	const size_type char_count = UTF8CharCount();

	if (start >= char_count || end > char_count || start >= end)
		throw CESL::Index_Out_Of_Range("Start or end index out of range in UTF8Substring.");

	if (length == 0)
		throw CESL::Empty_String("Length cannot be zero in UTF8Substring.");

	if (start + length > end)
		throw CESL::Index_Out_Of_Range("Length exceeds substring bounds in UTF8Substring.");

	return CESL::utf8::sub(*this, start, length);
}

void CESL::basic_String<char>::swap(String& other) noexcept
{
	m_data.swap(other.m_data);
}

bool CESL::basic_String<char>::is_clear() const noexcept
{
	return empty();
}

bool CESL::basic_String<char>::is_empty() const noexcept
{
	return empty();
}

bool CESL::basic_String<char>::is_not_empty() const noexcept
{
	return !empty();
}

bool CESL::basic_String<char>::is_not_clear() const noexcept
{
	return !empty();
}

bool CESL::basic_String<char>::is_whitespace() const noexcept
{

	return std::all_of(m_data.begin(), m_data.end(), [](unsigned char c) { return std::isspace(c); });
}

bool CESL::basic_String<char>::is_not_whitespace() const noexcept
{
	return !is_whitespace();
}

bool CESL::basic_String<char>::is_digit() const noexcept
{
	return std::all_of(m_data.begin(), m_data.end(), [](unsigned char c) { return std::isdigit(c); });
}

bool CESL::basic_String<char>::is_not_digit() const noexcept
{
	return !is_digit();
}

bool CESL::basic_String<char>::is_alpha() const noexcept
{
	return std::all_of(m_data.begin(), m_data.end(), [](unsigned char c) { return std::isalpha(c); });
}

bool CESL::basic_String<char>::is_not_alpha() const noexcept
{
	return !is_alpha();
}

bool CESL::basic_String<char>::is_alnum() const noexcept
{
	return std::all_of(m_data.begin(), m_data.end(), [](unsigned char c) { return std::isalnum(c); });
}

bool CESL::basic_String<char>::is_not_alnum() const noexcept
{
	return !is_alnum();
}

bool CESL::basic_String<char>::is_lower() const noexcept
{
	return std::all_of(m_data.begin(), m_data.end(), [](unsigned char c) { return std::islower(c); });
}

bool CESL::basic_String<char>::is_not_lower() const noexcept
{
	return !is_lower();
}

bool CESL::basic_String<char>::is_upper() const noexcept
{
	return std::all_of(m_data.begin(), m_data.end(), [](unsigned char c) { return std::isupper(c); });
}

bool CESL::basic_String<char>::is_not_upper() const noexcept
{
	return !is_upper();
}

bool CESL::basic_String<char>::is_ascii() const noexcept
{
	return std::all_of(m_data.begin(), m_data.end(), [](unsigned char c) { return c <= 127; });
}

bool CESL::basic_String<char>::is_not_ascii() const noexcept
{
	return !is_ascii();
}

bool CESL::basic_String<char>::is_printable() const noexcept
{
	return std::all_of(m_data.begin(), m_data.end(), [](unsigned char c) { return std::isprint(c); });
}

bool CESL::basic_String<char>::is_not_printable() const noexcept
{
	return !is_printable();
}

bool CESL::basic_String<char>::is_graphical() const noexcept
{
	return std::all_of(m_data.begin(), m_data.end(), [](unsigned char c) { return std::isgraph(c); });
}

bool CESL::basic_String<char>::is_not_graphical() const noexcept
{
	return !is_graphical();
}

bool CESL::basic_String<char>::is_punctuation() const noexcept
{
	return std::all_of(m_data.begin(), m_data.end(), [](unsigned char c) { return std::ispunct(c); });
}

bool CESL::basic_String<char>::is_not_punctuation() const noexcept
{
	return !is_punctuation();
}

bool CESL::basic_String<char>::is_control() const noexcept
{
	return std::all_of(m_data.begin(), m_data.end(), [](unsigned char c) { return std::iscntrl(c); });
}

bool CESL::basic_String<char>::is_not_control() const noexcept
{
	return !is_control();
}

bool CESL::basic_String<char>::is_hex() const noexcept
{
	return std::all_of(m_data.begin(), m_data.end(), [](unsigned char c) { return std::isxdigit(c); });
}

bool CESL::basic_String<char>::is_not_hex() const noexcept
{
	return !is_hex();
}

bool CESL::basic_String<char>::is_base64() const noexcept
{
	return std::all_of(m_data.begin(), m_data.end(), [](unsigned char c) {
		return (std::isalnum(c) || c == '+' || c == '/' || c == '=');
		});
}

bool CESL::basic_String<char>::is_not_base64() const noexcept
{
	return !is_base64();
}

bool CESL::basic_String<char>::is_utf8() const noexcept
{
	return CESL::utf8::is_valid(*this);
}

bool CESL::basic_String<char>::is_not_utf8() const noexcept
{
	return !is_utf8();
}

bool CESL::basic_String<char>::is_regex_string() const noexcept
{
	return std::all_of(m_data.begin(), m_data.end(), [](unsigned char c) {
		return (std::isalnum(c) || std::ispunct(c) || std::isspace(c));
		});
}

bool CESL::basic_String<char>::is_not_regex_string() const noexcept
{
	return !is_regex_string();
}

void CESL::basic_String<char>::reset(const StdString& _data)
{
	m_data = _data;
}

void CESL::basic_String<char>::reset(StdString&& _data) noexcept
{
	m_data = std::move(_data);
}

void CESL::basic_String<char>::reset(const char* _data) noexcept
{
	m_data = _data;
}

void CESL::basic_String<char>::reset(const String& _data)
{
	m_data = _data.m_data;
}

void CESL::basic_String<char>::reset(String&& _data) noexcept
{
	m_data = std::move(_data.m_data);
}

void CESL::basic_String<char>::reset()
{
	m_data.clear();
}

void CESL::basic_String<char>::reverse()
{
	m_data = CESL::utf8::reverse(*this).s_str();
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::count(char ch) const
{
	if (m_data.empty())
		throw CESL::Empty_String("Cannot count characters in an empty string.");

	size_type count = 0;

	while (true) {
		size_type pos = m_data.find(ch, count);
		if (pos == npos) {
			break;
		}
		++count;
	}

	return count;
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::count(const String& str) const
{
	if (m_data.empty())
		throw CESL::Empty_String("Cannot count substrings in an empty string.");

	if (str.empty())
		throw CESL::Invalid_Argument("The substring cannot be empty in count.");

	if (str.size() > m_data.size())
		throw CESL::Invalid_Argument("The substring cannot be larger than the string in count.");

	size_type count = 0;

	while (true) {
		size_type pos = m_data.find(str.m_data, count);
		if (pos == npos) {
			break;
		}
		++count;
	}

	return count;
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::count(StdString_view str) const
{
	if (m_data.empty())
		throw CESL::Empty_String("Cannot count substrings in an empty string.");

	if (str.empty())
		throw CESL::Invalid_Argument("The substring cannot be empty in count.");

	if (str.size() > m_data.size())
		throw CESL::Invalid_Argument("The substring cannot be larger than the string in count.");

	if (str.size() == 1)
		return count(str[0]);

	size_type count = 0;

	while (true) {
		size_type pos = m_data.find(str, count);
		if (pos == npos) {
			break;
		}
		++count;
	}

	return count;
}

void CESL::basic_String<char>::join(String data)
{
	if (data.empty())
		throw CESL::Invalid_Argument("The string to join cannot be empty.");

	if (m_data.empty())
		throw CESL::Empty_String("Cannot join to an empty string.");

	size_t total_len = 0;
	for (const auto& part : m_data) {
		total_len += 1;
	}
	total_len += data.size() * (m_data.size() - 1);

	String result;
	result.reserve(total_len);

	auto it = m_data.begin();
	result += *it;
	++it;

	for (; it != m_data.end(); ++it) {
		result += data;
		result += *it;
	}

	m_data = std::move(result.m_data);
}

void CESL::basic_String<char>::join(const StdString& data)
{
	if (data.empty())
		throw CESL::Invalid_Argument("The string to join cannot be empty.");

	if (m_data.empty())
		throw CESL::Empty_String("Cannot join to an empty string.");

	size_t total_len = 0;
	for (const auto& part : m_data) {
		total_len += 1;
	}
	total_len += data.size() * (m_data.size() - 1);

	String result;
	result.reserve(total_len);

	auto it = m_data.begin();
	result += *it;
	++it;

	for (; it != m_data.end(); ++it) {
		result += data;
		result += *it;
	}

	m_data = std::move(result.m_data);
}

void CESL::basic_String<char>::join(const char* data)
{
	if (data == nullptr || *data == '\0')
		throw CESL::Invalid_Argument("The string to join cannot be null or empty.");

	if (m_data.empty())
		throw CESL::Empty_String("Cannot join to an empty string.");

	size_t total_len = 0;
	for (const auto& part : m_data) {
		total_len += 1;
	}
	total_len += strlen(data) * (m_data.size() - 1);

	String result;
	result.reserve(total_len);

	auto it = m_data.begin();
	result += *it;
	++it;

	for (; it != m_data.end(); ++it) {
		result += data;
		result += *it;
	}

	m_data = std::move(result.m_data);
}

void CESL::basic_String<char>::join(char data)
{
	if (m_data.empty())
		throw CESL::Empty_String("Cannot join to an empty string.");

	size_t total_len = 0;
	for (const auto& part : m_data) {
		total_len += 1;
	}
	total_len += 1 * (m_data.size() - 1);

	String result;
	result.reserve(total_len);

	auto it = m_data.begin();
	result += *it;
	++it;

	for (; it != m_data.end(); ++it) {
		result += data;
		result += *it;
	}

	m_data = std::move(result.m_data);
}

CESL::basic_String<char> CESL::basic_String<char>::create()
{
    return String{ "" };
}

istream& operator>>(istream& is, CESL::basic_String<char>& str)
{
    StdString data;

    is >> data;
    str = data;

    return is;
}

ostream& operator<<(ostream& os, const CESL::basic_String<char>& str)
{
	return os << str.s_str();
}

std::istream& CESL::getline(std::istream& is, String& str, char delim)
{
	std::getline(is, str.m_data, delim);
	return is;
}

CESL::basic_String<char> CESL::operator""_sp(const char* data, size_t size)
{
	return String(data, size);
}

CESL::Invalid_Format::Invalid_Format(const StdString& msg) : String_Error(msg) {}

CESL::Invalid_Format::Invalid_Format(const char* msg) : String_Error(msg ? msg : "One or more errors occurred during the formatting operation.") {}

CESL::basic_String<char>::size_type CESL::basic_String<char>::find_first_not_of(const String& chars, pos_type pos) const noexcept
{
	return m_data.find_first_not_of(chars.m_data, pos);
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::find_first_not_of(const char* chars, pos_type pos) const noexcept
{
	return m_data.find_first_not_of(chars, pos);
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::find_first_not_of(char ch, pos_type pos) const noexcept
{
	return m_data.find_first_not_of(ch, pos);
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::find_last_not_of(const String& chars, pos_type pos) const noexcept
{
	return m_data.find_last_not_of(chars.m_data, pos);
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::find_last_not_of(const char* chars, pos_type pos) const noexcept
{
	return m_data.find_last_not_of(chars, pos);
}

CESL::basic_String<char>::size_type CESL::basic_String<char>::find_last_not_of(char ch, pos_type pos) const noexcept
{
	return m_data.find_last_not_of(ch, pos);
}

void CESL::swap(String& lhs, String& rhs) noexcept
{
	lhs.swap(rhs);
}
