// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_
//
// <CESL/Version.h> — single source of truth for library version macros.
#ifndef CESL_VERSION_H_
#define CESL_VERSION_H_

#define CESL_VERSION_MAJOR 13
#define CESL_VERSION_MINOR 1
#define CESL_VERSION_PATCH 0
#define CESL_VERSION "13.1.0"

// Numeric version code: MAJOR * 10000 + MINOR * 100 + PATCH.
#define CESL_VERSION_CODE \
    (CESL_VERSION_MAJOR * 10000 + CESL_VERSION_MINOR * 100 + CESL_VERSION_PATCH)

// Version comparison helpers for preprocessor guards.
#define CESL_VERSION_AT_LEAST(major, minor, patch) \
    (CESL_VERSION_CODE >= ((major) * 10000 + (minor) * 100 + (patch)))
#define CESL_VERSION_LESS_THAN(major, minor, patch) \
    (CESL_VERSION_CODE < ((major) * 10000 + (minor) * 100 + (patch)))

#endif // CESL_VERSION_H_
