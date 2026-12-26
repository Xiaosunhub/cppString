// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_
//
// <CESL/Export.h> — symbol visibility and portable declaration macros.
#ifndef CESL_EXPORT_H_
#define CESL_EXPORT_H_

#include <CESL/Config.h>

// Export control. A static library (the vcpkg default) needs no decoration;
// shared builds opt in with CESL_BUILD_SHARED / CESL_EXPORTS.
#if defined(CESL_EXPORT)
    // A caller-supplied definition always wins.
#elif defined(CESL_BUILD_SHARED)
#   if defined(CESL_PLATFORM_WINDOWS)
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

#ifndef CESL_INLINE
#   define CESL_INLINE inline
#endif

#ifndef CESL_NODISCARD
#   if CESL_CPP_STANDARD >= 201703L
#       define CESL_NODISCARD [[nodiscard]]
#   else
#       define CESL_NODISCARD
#   endif
#endif

#ifndef CESL_NOEXCEPT
#   define CESL_NOEXCEPT noexcept
#endif

#ifndef CESL_DEPRECATED
#   define CESL_DEPRECATED(msg) [[deprecated(msg)]]
#endif

#ifndef CESL_UNREACHABLE
#   if defined(_MSC_VER)
#       define CESL_UNREACHABLE() __assume(0)
#   elif defined(__GNUC__) || defined(__clang__)
#       define CESL_UNREACHABLE() __builtin_unreachable()
#   else
#       define CESL_UNREACHABLE() ((void)0)
#   endif
#endif

#endif // CESL_EXPORT_H_
