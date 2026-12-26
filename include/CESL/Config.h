// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_
//
// <CESL/Config.h> — compile-time configuration, platform and compiler macros.
#ifndef CESL_CONFIG_H_
#define CESL_CONFIG_H_

#include <CESL/Version.h>

// Suppress Windows min/max macros so std::numeric_limits<T>::max() and
// std::min/std::max remain usable when <windows.h> is included.
#ifndef NOMINMAX
#   define NOMINMAX
#endif

// ---- platform detection ----------------------------------------------
#if defined(_WIN32) || defined(_WIN64)
#   define CESL_PLATFORM_WINDOWS 1
#elif defined(__linux__)
#   define CESL_PLATFORM_LINUX 1
#elif defined(__APPLE__)
#   define CESL_PLATFORM_APPLE 1
#elif defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__)
#   define CESL_PLATFORM_BSD 1
#else
#   define CESL_PLATFORM_UNKNOWN 1
#endif

#if defined(CESL_PLATFORM_WINDOWS)
#   define CESL_OS_NAME "Windows"
#elif defined(CESL_PLATFORM_LINUX)
#   define CESL_OS_NAME "Linux"
#elif defined(CESL_PLATFORM_APPLE)
#   define CESL_OS_NAME "Apple"
#elif defined(CESL_PLATFORM_BSD)
#   define CESL_OS_NAME "BSD"
#else
#   define CESL_OS_NAME "Unknown"
#endif

// ---- compiler detection ----------------------------------------------
#if defined(_MSC_VER)
#   define CESL_COMPILER_MSVC 1
#   define CESL_COMPILER_NAME "MSVC"
#elif defined(__clang__)
#   define CESL_COMPILER_CLANG 1
#   define CESL_COMPILER_NAME "Clang"
#elif defined(__GNUC__)
#   define CESL_COMPILER_GCC 1
#   define CESL_COMPILER_NAME "GCC"
#else
#   define CESL_COMPILER_UNKNOWN 1
#   define CESL_COMPILER_NAME "Unknown"
#endif

// ---- language standard (MSVC defaults __cplusplus to 199711L) ---------
#if defined(_MSVC_LANG)
#   define CESL_CPP_STANDARD _MSVC_LANG
#else
#   define CESL_CPP_STANDARD __cplusplus
#endif

#if CESL_CPP_STANDARD >= 202302L
#   define CESL_HAS_CXX23 1
#elif CESL_CPP_STANDARD >= 202002L
#   define CESL_HAS_CXX20 1
#elif CESL_CPP_STANDARD >= 201703L
#   define CESL_HAS_CXX17 1
#endif

// ---- endianness -------------------------------------------------------
#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__)
#   if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#       define CESL_LITTLE_ENDIAN 1
#   else
#       define CESL_BIG_ENDIAN 1
#   endif
#else
#   define CESL_LITTLE_ENDIAN 1 // x86 / x64 / ARM-LE default
#endif

// ---- feature switches (override before including CESL/Config.h) -------
#ifndef CESL_ENABLE_EXCEPTIONS
#   if defined(__cpp_exceptions) || defined(_CPPUNWIND)
#       define CESL_ENABLE_EXCEPTIONS 1
#   else
#       define CESL_ENABLE_EXCEPTIONS 0
#   endif
#endif

#ifndef CESL_ENABLE_RTTI
#   if defined(__cpp_rtti) || defined(_CPPRTTI)
#       define CESL_ENABLE_RTTI 1
#   else
#       define CESL_ENABLE_RTTI 0
#   endif
#endif

#ifndef CESL_MAX_NESTING_DEPTH
#   define CESL_MAX_NESTING_DEPTH 512
#endif

// ---- convenience macros ----------------------------------------------
#define CESL_STRINGIFY_IMPL(x) #x
#define CESL_STRINGIFY(x) CESL_STRINGIFY_IMPL(x)
#define CESL_CONCAT_IMPL(a, b) a##b
#define CESL_CONCAT(a, b) CESL_CONCAT_IMPL(a, b)

#endif // CESL_CONFIG_H_
