// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Ender_
//
// <CESL/CESL.h> — umbrella entry point (aggregate modules on demand).
//
// Including <CESL/CESL.h> always provides Config, Export, Version and the
// core String module. Additional modules can be enabled individually with
// CESL_WITH_<MODULE> (or all at once with CESL_WITH_ALL) before inclusion.
#ifndef CESL_CESL_H_
#define CESL_CESL_H_

#include <CESL/Config.h>
#include <CESL/Export.h>
#include <CESL/Version.h>

// Core string module is always available.
#include <CESL/String/cppString.h>

#ifdef CESL_WITH_ALL
#   define CESL_WITH_STRING 1
#   define CESL_WITH_THREAD 1
#   define CESL_WITH_CONTAINER 1
#   define CESL_WITH_ALGORITHM 1
#   define CESL_WITH_MEMORY 1
#   define CESL_WITH_IO 1
#   define CESL_WITH_DATA 1
#   define CESL_WITH_META 1
#   define CESL_WITH_UTILITY 1
#   define CESL_WITH_NETWORK 1
#   define CESL_WITH_MATH 1
#   define CESL_WITH_TIME 1
#   define CESL_WITH_SYSTEM 1
#   define CESL_WITH_ENCODING 1
#   define CESL_WITH_CRYPTO 1
#   define CESL_WITH_TEST 1
#endif

#ifdef CESL_WITH_STRING
#   include <CESL/String/utf8.h>
#   include <CESL/String/string_view_utils.h>
#   include <CESL/String/string_utils.h>
#   include <CESL/String/format.h>
#   include <CESL/String/case_convert.h>
#   include <CESL/String/numeric_convert.h>
#   include <CESL/String/encoding.h>
#   include <CESL/String/wildcard.h>
#endif

#ifdef CESL_WITH_THREAD
#   include <CESL/Thread/thread_pool.h>
#   include <CESL/Thread/task_queue.h>
#   include <CESL/Thread/async_task.h>
#endif

#ifdef CESL_WITH_CONTAINER
#   include <CESL/Container/small_vector.h>
#   include <CESL/Container/flat_map.h>
#   include <CESL/Container/flat_set.h>
#   include <CESL/Container/ring_buffer.h>
#   include <CESL/Container/bimap.h>
#endif

#ifdef CESL_WITH_ALGORITHM
#   include <CESL/Algorithm/sort_utils.h>
#   include <CESL/Algorithm/search_utils.h>
#   include <CESL/Algorithm/hash_utils.h>
#endif

#ifdef CESL_WITH_MEMORY
#   include <CESL/Memory/arena_allocator.h>
#   include <CESL/Memory/scope_guard.h>
#endif

#ifdef CESL_WITH_IO
#   include <CESL/IO/file.h>
#   include <CESL/IO/file_system.h>
#   include <CESL/IO/binary_reader.h>
#   include <CESL/IO/binary_writer.h>
#endif

#ifdef CESL_WITH_DATA
#   include <CESL/Data/json.h>
#   include <CESL/Data/csv.h>
#   include <CESL/Data/ini.h>
#   include <CESL/Data/xml.h>
#endif

#ifdef CESL_WITH_META
#   include <CESL/Meta/concepts.h>
#   include <CESL/Meta/type_traits.h>
#   include <CESL/Meta/type_list.h>
#endif

#ifdef CESL_WITH_UTILITY
#   include <CESL/Utility/logger.h>
#   include <CESL/Utility/timer.h>
#   include <CESL/Utility/random.h>
#   include <CESL/Utility/result.h>
#   include <CESL/Utility/rate_limiter.h>
#endif

#ifdef CESL_WITH_NETWORK
#   include <CESL/Network/url.h>
#   include <CESL/Network/http_client.h>
#endif

#ifdef CESL_WITH_MATH
#   include <CESL/Math/vector2.h>
#   include <CESL/Math/vector3.h>
#   include <CESL/Math/matrix.h>
#endif

#ifdef CESL_WITH_TIME
#   include <CESL/Time/datetime.h>
#   include <CESL/Time/duration.h>
#endif

#ifdef CESL_WITH_SYSTEM
#   include <CESL/System/process.h>
#   include <CESL/System/environment.h>
#endif

#ifdef CESL_WITH_ENCODING
#   include <CESL/Encoding/base64.h>
#   include <CESL/Encoding/hex.h>
#   include <CESL/Encoding/url_encode.h>
#endif

#ifdef CESL_WITH_CRYPTO
#   include <CESL/Crypto/crc.h>
#   include <CESL/Crypto/hash_sha256.h>
#endif

#ifdef CESL_WITH_TEST
#   include <CESL/Test/test_macros.h>
#   include <CESL/Test/test_case.h>
#   include <CESL/Test/test_runner.h>
#endif

#endif // CESL_CESL_H_
