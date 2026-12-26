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

// <CESL/System/dynamic_library.h> — RAII dynamic library loader (LoadLibrary / dlopen)
#ifndef CESL_SYSTEM_DYNAMIC_LIBRARY_H_
#define CESL_SYSTEM_DYNAMIC_LIBRARY_H_

#include <CESL/Config.h>
#include <CESL/String/cppString.h>

#ifdef _WIN32
#   include <windows.h>
#else
#   include <dlfcn.h>
#endif

namespace CESL {
namespace system {

#ifdef _WIN32
using library_handle = HMODULE;
inline library_handle open_library(const char* path) { return LoadLibraryA(path); }
inline void close_library(library_handle h) noexcept { if (h) FreeLibrary(h); }
inline void* lookup_symbol(library_handle h, const char* name) noexcept
{ return h ? reinterpret_cast<void*>(GetProcAddress(h, name)) : nullptr; }
#else
using library_handle = void*;
inline library_handle open_library(const char* path) { return dlopen(path, RTLD_NOW); }
inline void close_library(library_handle h) noexcept { if (h) dlclose(h); }
inline void* lookup_symbol(library_handle h, const char* name) noexcept
{ return h ? dlsym(h, name) : nullptr; }
#endif

class SharedLibrary {
public:
    SharedLibrary() = default;
    explicit SharedLibrary(const String& path) : m_handle(open_library(path.c_str()))
    {
        if (!m_handle)
            throw CESL::Invalid_Operation("system: cannot load shared library");
    }
    ~SharedLibrary() { close(); }
    SharedLibrary(const SharedLibrary&) = delete;
    SharedLibrary& operator=(const SharedLibrary&) = delete;
    SharedLibrary(SharedLibrary&& o) noexcept : m_handle(o.m_handle) { o.m_handle = nullptr; }
    SharedLibrary& operator=(SharedLibrary&& o) noexcept
    { if (this != &o) { close(); m_handle = o.m_handle; o.m_handle = nullptr; } return *this; }
    bool loaded() const noexcept { return m_handle != nullptr; }
    void close() noexcept { if (m_handle) { close_library(m_handle); m_handle = nullptr; } }
    void* symbol(const char* name) const
    {
        void* p = lookup_symbol(m_handle, name);
        if (!p) throw CESL::Invalid_Operation("system: symbol not found");
        return p;
    }
    template <class Fn>
    Fn symbol_as(const char* name) const { return reinterpret_cast<Fn>(symbol(name)); }
private:
    library_handle m_handle = nullptr;
};

} // namespace system
} // namespace CESL

#endif // CESL_SYSTEM_DYNAMIC_LIBRARY_H_
