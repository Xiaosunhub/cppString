# Originality / 原创性声明

**cppString** is an independently written library. All 87 published source
files — 44 public headers in `include/cppString/` (8 of them in
`include/cppString/langcvt/`) and 43 implementations in `src/` — were authored
for this project; every one of them carries an `SPDX-License-Identifier: MIT`
line and the same copyright notice (`Copyright (c) 2025-2026 Ender_`). The
project is distributed under the [MIT License](LICENSE).

本项目的 87 个文件（44 个公开头文件位于 `include/cppString/`，其中 8 个位于
`include/cppString/langcvt/`，43 个实现文件位于 `src/`）均为独立编写，统一带有 SPDX
标识与版权声明，采用 MIT 许可。其中 `macro.h` 是 header-only 模块，没有对应的
实现文件。**没有复制、移植或改写任何第三方库的源代码**，也没有任何
第三方运行时依赖：实现只使用 C++23 标准库与系统 API（Windows 下 `file` 模块通过
条件编译调用系统 API，其他平台走 POSIX 路径）。`langcvt` 仅在用户机器上调用
已安装的 Python / Java / Node.js 解释器与 C / C++ / Rust / C# 编译器，
不捆绑其任何源码或二进制。

## What was checked / 审查范围

The 5.4.1 release includes a source audit for external authorship markers:

- scanned all published `.h` / `.cpp` files for `copyright`, `license`,
  external URLs, author tags, and phrases such as "adapted from",
  "based on", "ported from", "taken from", plus names of well-known
  third-party libraries — **no external code attribution was found**;
- every file now has an identical, self-consistent SPDX/copyright header
  (nine files previously had no header at all; those were added);
- include guards using reserved identifiers (`__INC_*`) were replaced with
  project-owned `CPPSTRING_*_H_` guards;
- the calendar conversion in `datetime.cpp` was **rewritten from scratch** in
  5.4.1. Earlier code followed the structure of a widely published civil-date
  formula. The current implementation is independent: it reduces any date
  into one 400-year Gregorian cycle (146097 days) and counts the remaining
  years and months directly from the leap rule. Public behaviour is unchanged
  (verified by round-trip regression tests across cycle boundaries).

5.4.1 还把日期换算算法整体重写为独立实现（不再沿用任何已公开的日期公式
代码结构），并用跨 400 年周期边界的往返测试验证行为不变。

The 5.4.2 bug-fix release touches only `json.cpp`, `url.h`, `url.cpp`,
`csv.cpp` and `datetime.cpp`. Every change is an independent fix derived from
the public specifications below (RFC 8259, RFC 3986, RFC 4180) or from plain
integer-overflow reasoning; no third-party source code was consulted or
incorporated. The SPDX headers and authorship of all 42 files are unchanged.

5.4.2 的缺陷修复仅涉及 `json.cpp`、`url.h`、`url.cpp`、`csv.cpp` 与
`datetime.cpp`，均依据上表公开规范或整数溢出分析独立实现，没有参考或引入
任何第三方源码；42 个文件的 SPDX 头与作者声明保持不变。

The 5.5.0 release adds two files, `exec.h` and `exec.cpp`. They are written
from scratch against the documented Win32 and POSIX process APIs
(CreateProcessW / anonymous pipes / job objects, fork / execvp / poll) and
the documented PowerShell `-EncodedCommand` convention. No code from a
third-party process or subprocess library is used; every published file
still carries the same SPDX header and copyright notice.

5.5.0 新增 `exec.h` 与 `exec.cpp` 两个文件，依据公开文档中的 Win32 / POSIX
进程接口（CreateProcessW、匿名管道、Job Object，以及 fork / execvp / poll）
和 PowerShell `-EncodedCommand` 约定独立编写，未使用任何第三方进程封装库；
全部发布文件仍保持统一的 SPDX 头与版权声明。

The 5.6.0 release only moves files and adds a small convenience layer. The
44 existing sources were relocated from `include/cppString/` into the split
`include/cppString/*.h` + `src/*.cpp` layout with no content rewrite; the new
`execute` / `getExecResult` overloads in `exec.h` / `exec.cpp` are thin wrappers
around the existing `run()` implementation, and the actuator-to-shell mapping
is a plain name lookup written for this project (the C++ default-argument rule
is a language constraint, not borrowed code). No file was added, no third-party
source was consulted, and all SPDX headers are unchanged.

5.6.0 只做目录拆分与少量便捷接口：44 个已有文件从 `include/cppString/`
原样迁移到 `include/cppString/*.h` + `src/*.cpp` 的新布局，未改写内容；
`exec.h` / `exec.cpp` 中的 `execute` / `getExecResult` 只是对现有 `run()`
的薄封装，执行器名称到 shell 的映射是本项目自写的普通名称查表（默认参数不能
位于非默认参数之前属于 C++ 语言规则，并非引用他人代码）。没有新增文件，
未参考或引入任何第三方源码，全部 SPDX 头保持不变。

The 5.6.1 release changes only `json.cpp`, `url.cpp`, `validate.cpp` and the
comment in `csv.h`. Every fix is an independent correction derived from the
public specifications below (RFC 8259 object names, RFC 6901 escape rules,
RFC 3986 query strings, CIDR notation) or from direct reasoning about the
library's own data structures. No file was added, no third-party source was
consulted, and all 44 SPDX headers remain unchanged.

5.6.1 仅改动 `json.cpp`、`url.cpp`、`validate.cpp` 及 `csv.h` 的注释，全部
依据上表公开规范（RFC 8259 对象键、RFC 6901 转义规则、RFC 3986 查询串、CIDR
记法）或对本项目自身数据结构的直接分析独立修正；没有新增文件，未参考或引入
任何第三方源码，44 个文件的 SPDX 头保持不变。

The 5.6.2 release changes only `coding.cpp`. The correction follows from the
library's own documented contract and the public specifications below;
no file was added, no third-party source was consulted, and all 44 SPDX
headers remain unchanged.

5.6.2 仅改动 `coding.cpp`，依据本项目自身文档契约与上表公开规范独立修正；
没有新增文件，未参考或引入任何第三方源码，44 个文件的 SPDX 头保持不变。

The 5.6.3 release changes only `csv.cpp`. The correction follows from the
library's own documented contract and the public specifications below;
no file was added, no third-party source was consulted, and all 44 SPDX
headers remain unchanged.

5.6.3 仅改动 `csv.cpp`，依据本项目自身文档契约与上表公开规范独立修正；
没有新增文件，未参考或引入任何第三方源码，44 个文件的 SPDX 头保持不变。

The 5.6.4 release changes only `csv.cpp`. The correction follows from the
library's own documented contract and the public specifications below;
no file was added, no third-party source was consulted, and all 44 SPDX
headers remain unchanged.

5.6.4 仅改动 `csv.cpp`，依据本项目自身文档契约与上表公开规范独立修正；
没有新增文件，未参考或引入任何第三方源码，44 个文件的 SPDX 头保持不变。

The 5.6.5 release changes only `utf8.cpp`. The correction follows from the
library's own documented contract and the public specifications below;
no file was added, no third-party source was consulted, and all 44 SPDX
headers remain unchanged.

5.6.5 仅改动 `utf8.cpp`，依据本项目自身文档契约与上表公开规范独立修正；
没有新增文件，未参考或引入任何第三方源码，44 个文件的 SPDX 头保持不变。

The 5.6.6 release changes only `cppString.cpp`. The correction follows from the
library's own documented contract and the public specifications below;
no file was added, no third-party source was consulted, and all 44 SPDX
headers remain unchanged.

5.6.6 仅改动 `cppString.cpp`，依据本项目自身文档契约与上表公开规范独立修正；
没有新增文件，未参考或引入任何第三方源码，44 个文件的 SPDX 头保持不变。

The 5.6.7 release changes only `cppString.cpp`. The correction follows from the
library's own documented contract and the public specifications below;
no file was added, no third-party source was consulted, and all 44 SPDX
headers remain unchanged.

5.6.7 仅改动 `cppString.cpp`，依据本项目自身文档契约与上表公开规范独立修正；
没有新增文件，未参考或引入任何第三方源码，44 个文件的 SPDX 头保持不变。

The 5.6.8 release changes only `file.cpp`. The correction follows from the
library's own documented contract and the public specifications below;
no file was added, no third-party source was consulted, and all 44 SPDX
headers remain unchanged.

5.6.8 仅改动 `file.cpp`，依据本项目自身文档契约与上表公开规范独立修正；
没有新增文件，未参考或引入任何第三方源码，44 个文件的 SPDX 头保持不变。

The 5.6.9 release changes only `cppString.cpp`. The correction follows from the
library's own documented contract and the public specifications below;
no file was added, no third-party source was consulted, and all 44 SPDX
headers remain unchanged.

5.6.9 仅改动 `cppString.cpp`，依据本项目自身文档契约与上表公开规范独立修正；
没有新增文件，未参考或引入任何第三方源码，44 个文件的 SPDX 头保持不变。

The 5.6.10 release changes only `semver.cpp`. The correction follows from the
library's own documented contract and the public specifications below;
no file was added, no third-party source was consulted, and all 44 SPDX
headers remain unchanged.

5.6.10 仅改动 `semver.cpp`，依据本项目自身文档契约与上表公开规范独立修正；
没有新增文件，未参考或引入任何第三方源码，44 个文件的 SPDX 头保持不变。

The 5.7.0 release adds two files, `toml.h` and `toml.cpp`. The reader is an
independent recursive-descent implementation of the TOML 1.0 core subset; the
writer and the shared `json::Value` document model are part of this project.
Only the published TOML 1.0 specification (toml.io) was consulted for the
grammar, and no third-party parser source was copied. All 46 published files
carry the same SPDX header and copyright notice.

5.7.0 新增 `toml.h` 与 `toml.cpp` 两个文件。解析器依据 TOML 1.0 公开规范
（toml.io）独立实现递归下降解析，序列化器与共用的 `json::Value` 数据模型
均为本项目自有代码；未参考或引入任何第三方解析器源码。当时的 46 个发布文件
保持统一的 SPDX 头与版权声明。

The 6.0.0 release adds one header-only file, `macro.h`. Every macro in it —
two-stage stringizing and concatenation, version-code gates, compiler /
platform detection, portability attributes, source-location diagnostics and
assert helpers — is written from scratch against the C++ standard's defined
preprocessor and attribute rules. No third-party header, framework, or macro
collection was copied or adapted. The version macros are shared with
`cppString.h`; the new file brings the published total to 47 files (24 headers,
23 implementations) and keeps the same SPDX header and copyright notice.

6.0.0 新增一个纯头文件 `macro.h`。其中所有宏（两阶段字符串化与连接、版本码
门控、编译器 / 平台探测、可移植属性、源码位置诊断与断言辅助）均依据 C++
标准规定的预处理器与属性规则从零编写，未复制或改写任何第三方头文件、框架
或宏集合。版本宏与 `cppString.h` 共用；发布文件总数增至 47 个（24 头文件、
23 实现文件），保持统一的 SPDX 头与版权声明。

The 6.1.0 release adds two files, `csurl.h` and `csurl.cpp`: a small
synchronous HTTP client written against the WinHTTP system API on Windows and
POSIX sockets elsewhere. No curl, libcurl, or any third-party HTTP code was
used or copied. URL parsing reuses this project's own `cppstr::url` module. Only
publicly documented WinHTTP / BSD socket APIs were consulted. All 49 published
files keep the same SPDX header and copyright notice.

6.1.0 新增 `csurl.h` 与 `csurl.cpp` 两个文件：基于 Windows 系统 WinHTTP API
与 POSIX socket 独立编写的轻量同步 HTTP 客户端，未使用或复制 curl、libcurl
或任何第三方 HTTP 代码，URL 解析复用本项目自有 `cppstr::url` 模块。仅参考公开的
WinHTTP / BSD socket 文档。全部 49 个发布文件保持统一的 SPDX 头与版权声明。

The 7.0.0 release is a namespace-only migration: all 49 published source
files (25 headers and 24 implementations) now use `cppstr` as their single
public namespace. No source file was added or removed, no third-party code was
consulted, and every SPDX header and copyright notice is unchanged. The test
harness was updated in lockstep but remains outside the published repository.

7.0.0 仅做命名空间迁移：全部 49 个发布源文件（25 个头文件、24 个实现文件）
统一使用 `cppstr` 作为唯一公开命名空间。没有增删源文件，未参考或引入任何
第三方代码，所有 SPDX 头与版权声明保持不变。测试文件同步更新但仍不入库。

The 7.3.0 release adds `algorithm.h` / `algorithm.cpp`
(`cppstr::algorithm`): Knuth-Morris-Pratt and Rabin-Karp search,
std-style permutations, UTF-8-aware LCS and common prefix/suffix helpers,
a sliding-window longest unique run, line sorting, byte rotation,
Roman numerals, run-length encoding and a Boyer-Moore majority vote.
Everything is written from scratch against the standard library and this
project's own `cppstr::utf8` helpers; the published source total is now
59 files, all with the same SPDX header and copyright notice.

7.3.0 新增 `algorithm.h` / `algorithm.cpp`（`cppstr::algorithm`）：KMP 与
Rabin-Karp 搜索、std 风格排列、UTF-8 感知的最长公共子序列与公共前缀/后缀、
滑动窗口最长无重复段、行排序、字节循环左移、罗马数字、游程编码与
Boyer-Moore 多数投票。全部基于标准库与本项目自有的 `cppstr::utf8` 辅助函数
从零编写，发布源文件总数现为 59 个，全部保持统一的 SPDX 头与版权声明。

The 7.4.0 release adds four compiled-language adapters under
`include/cppString/langcvt/` — `ccvt.h` / `cppcvt.h` / `rustcvt.h` /
`c#cvt.h` with implementations `ccvt.cpp`, `cppcvt.cpp`, `rustcvt.cpp` and
`csharpcvt.cpp` — plus a shared compile-and-run pipeline in
`langcvt.h` / `langcvt.cpp` (`temp_workspace`, `is_msvc_driver`,
`compile_and_run`). The adapters write user-provided source to a temporary
file and invoke whatever C / C++ / Rust / C# toolchain is already installed
on the machine (found through PATH and, on Windows, the documented .NET
Framework install locations); nothing is bundled, downloaded or embedded.
The published source total is now 67 files, all with the same SPDX header
and copyright notice.

7.5.0 adds `strcct.h` / `strcct.cpp` (`cppstr::strcct`, the "stringconcept"
module): compile-time concepts for string-like types, matching variable
templates, the `char_t` alias and concept-constrained helpers `concat`,
`join`, `to_view` and `byte_size`, implemented on top of the C++23 standard
library only (49 new compile-time `static_assert`s and 14 new runtime
assertions in the local suite). 7.5.1 adds 12 more concepts, their `is_*_v`
counterparts and the `is_empty` helper to the same two files, with 80 new
compile-time `static_assert`s and 5 runtime assertions (1374 runtime
assertions in total). The published source total remains 69 files — no new
module or files were added in 7.5.1.

7.6.0 adds `excel.h` / `excel.cpp` (`cppstr::excel`, .xlsx workbook support):
an in-house ZIP reader (stored + RFC 1951 DEFLATE, central directory,
Huffman decoding), a minimal OOXML XML layer (shared strings, inline strings,
numbers, booleans, formulas) and an OOXML writer using stored ZIP entries
with CRC-32 from the project's own `checksum.h`. No ZIP / XML / spreadsheet
library source was copied, downloaded, embedded or linked — the module uses
only the C++23 standard library and this project's own headers (`checksum.h`,
`csv.h`, `file.h`). The published source total is now 71 files (38 new
runtime assertions in the local suite, 1412 in total).

7.6.1 is a bug-fix release that touches only `excel.cpp` (no new files,
libraries or downloads): stricter `parse_ref` / `column_index` range checks,
CRC-32 validation of ZIP entries on read, a decompression-size cap in the
in-house inflate, boundary-checked attribute/element lookup in the minimal
XML layer, and classic-locale numeric parsing. All fixes were written from
scratch against the RFC 1951 / PKWARE APPNOTE / OOXML specifications; 11 new
runtime assertions were added (1423 in total).

7.6.2 is a performance-tuning release of the same `excel.cpp` (no new files,
no external code): the worksheet serializer and CSV export walk the ordered
cell map once instead of performing per-cell tree lookups, A1 references are
written directly into the output buffer, `Sheet::set` uses
`insert_or_assign`, and the XML attribute lookup avoids copying the start
tag prefix. All changes were written from scratch and keep the previous
behavior; the published source total remains 71 files (11 new runtime
assertions, 1434 in total).

7.7.0 adds `wpsword.h` / `wpsword.cpp` (`cppstr::wpsword`), two new files
written from scratch against the public PKWARE APPNOTE, RFC 1951 and ECMA-376
WordprocessingML specifications. The ZIP directory reader, inflate decoder,
CRC check, XML scanner, entity decoder and document model are original code;
the only project dependencies are this library's own `checksum.h` and
`file.h`. No document-processing library, WPS / Microsoft source, sample
document body or third-party code was copied or embedded; the offline test
constructs its own minimal stored-ZIP sample. The published source total is
73 files (42 new runtime assertions, 1476 in total).

7.8.0 adds `markdown.h` / `markdown.cpp` (`cppstr::markdown`), two more files
written from scratch for this project. The block/inline parser, HTML and
Markdown renderers and the optional `from_wpsword` bridge are original code
built only on C++23 facilities and this library's own headers; no Markdown
parser, renderer, grammar table or third-party source was copied, downloaded
or embedded. The published source total is 75 files (36 new runtime
assertions, 1512 in total).

7.9.0 adds `translate.h` / `translate.cpp` (`cppstr::translate`), two further
files written from scratch. The vocabulary, segmentation, spacing rules,
language detection and TSV handling are original code built only on C++23
facilities and this library's own headers. No translation corpus, dictionary,
phrase table or third-party source was copied, downloaded or embedded; the
built-in data is a small hand-written everyday vocabulary. The optional
backend callback only invokes a user-supplied function, so the module performs
no network access itself. The published source total is 77 files (34 new
runtime assertions, 1546 in total).

7.10.0 adds `coloroutput.h` / `coloroutput.cpp` (`cppstr::coloroutput`), two
more files written from scratch. The SGR builder, colour tables, clamping,
NO_COLOR / FORCE_COLOR handling and Windows virtual-terminal setup are
original code built on the C++23 standard library and this library's own
headers; no terminal library, colour table or third-party source was copied
or embedded. The published source total is 79 files (23 new runtime
assertions, 1569 in total).

7.10.1 is a bug-fix patch touching only `src/translate.cpp` and
`src/coloroutput.cpp`. It corrects Auto-language pivoting, TSV separator
validation and inline-punctuation spacing in the translator, and replaces the
unsafe `getenv` call in the colour module with `_dupenv_s`. No source file was
added or removed and no third-party code was introduced. The published source
total remains 79 files (5 new runtime assertions, 1574 in total).

8.0.0 renames the core class to `cppstr::basic_cppString<CharT, Traits,
Allocator>` and adds standard-style aliases (`cppString`, `wcppString`,
`u8cppString`, `u16cppString`, `u32cppString`). The generic primary template
is a new, independently written header-only implementation of the portable
string core; the `char` specialisation is the pre-existing implementation
moved under the new name with an extended set of standard typedefs. No third-
party code, STL implementation or generated source was copied. The published
source total stays at 80 files (13 new runtime assertions, 1604 in total).

13.1.0 adds three independently written header-only facilities:
`String/wildcard.h` (glob matching over `std::string_view` with the classic
two-pointer star backtracking algorithm, case folding, `matches_any`,
`is_pattern` and `base_path` helpers), `Container/bimap.h` (a one-to-one
bidirectional map built on two unordered maps that keeps the bijection
invariant when replacing either side) and `Utility/rate_limiter.h` (a
thread-safe token bucket using `std::chrono::steady_clock` with a lazy
refill calculation, a non-blocking `try_consume`, a condition-variable
blocking `consume` and rate/reset controls). The commit also introduces
`structure.txt`, a generated listing of the public include tree that is now
kept in the repository. Every file carries the SPDX MIT header; no
third-party source was copied. The published tree is 257 files (212 public
headers + 45 implementations) and the runtime suite has 1955 assertions,
all passing.

13.0.0 completes the thematic public header tree with sixteen modules
(`String`, `Thread`, `Container`, `Algorithm`, `Memory`, `IO`, `Data`, `Meta`,
`Utility`, `Network`, `Math`, `Time`, `System`, `Encoding`, `Crypto`, `Test`)
and four root-level headers (`CESL.h`, `Version.h`, `Config.h`, `Export.h`).
All 130 requested header paths plus four root headers are present, alongside
the v12 canonical/forwarding headers. Newly written header-only code includes
string/case/numeric/format helpers, thread synchronisation and task queues,
fixed/intrusive/LRU/pool/slot containers, arena allocators and scope guards,
binary and memory streams, YAML/JSON utilities, concepts/type_list/reflection,
UUID/Result/event/command-line utilities, RAII sockets and URL parsing, vector
and quaternion math, duration parsing/formatting, process/environment/dynamic-
library helpers, base64/hex/URL encoding, independently implemented MD5/SHA-1/
SHA-256/CRC-32 hashing, and a lightweight test runner. Every file carries the
SPDX MIT header; no third-party source was copied. The published tree is 254
files (209 public headers + 45 implementations) and the runtime suite has 1931
assertions, all passing.

12.0.0 reorganises the public header tree into ten thematic directories
(`String`, `Thread`, `Container`, `Algorithm`, `Data`, `Text`, `IO`,
`Document`, `Meta`, `Interop`). Canonical headers live in their category
directory; the old `<CESL/String/xxx.h>` paths remain as one-line forwarding
shims so no public include breaks. New code written for this release: the
`CESL::thread` header-only module (spin lock, latch, barrier, semaphore,
scoped thread, parallel_invoke) plus new APIs in `async` (parallel_transform),
`containers` (flat_set, ring_buffer), `meta` (more concepts/traits/compile-time
helpers) and `utility` (timer, random strings, validation helpers). Every
file still carries the SPDX MIT header; no third-party source was copied.

11.0.0 renames the project to C++ Enhanced Support Library (CESL). The
namespace, core class and module namespaces are now `CESL`, `CESL::String`
and `CESL::xxx`; public headers moved to `include/CESL/String/` (with
`langcvt/` underneath). Four new modules were written from scratch for this
project: `async` (thread pool, futures, parallel_for, lambda combinators),
`containers` (small_vector with inline storage, flat_map), `meta`
(concepts, type_list, fixed_string, numeric helpers) and `utility` (seeded
mt19937_64 RNG, FNV-1a hash, format/split/join, leveled logger). All build
on the C++23 standard library only; no third-party source was copied. The
published tree is 127 files (82 public headers in ten thematic directories + 45 implementations).

10.0.1 is a small boundary-fix patch on the 10.0.0 sources: numeric character
references in the XML unescape routine now accept zero padding and reject
overflowing values, and forbidden XML 1.0 `Char` values (NUL, surrogates,
non-characters) are kept verbatim instead of producing invalid UTF-8; the ZIP
reader now cross-checks the local header name against the central directory
entry before returning data. Five new runtime assertions bring the published
suite to 1780; the source file total stays at 87 files. No third-party code
was introduced.

10.0.0 is an overhaul release with three fronts, all written from scratch
for this project. The core-class character handling was corrected (characters
are no longer routed through the numeric constructors, character concatenation
overloads were added, and the pointer+length constructor is now binary-safe);
`zip.h` / `zip.cpp` consolidate the ZIP and inflate machinery that previously
lived embedded inside `excel.cpp`, `wpsword.cpp` and `pdf.cpp` into one shared,
independently written module (three duplicated copies removed, no third-party
code introduced); `xml.h` / `xml.cpp` add a zero-dependency XML DOM parser and
writer. The `replaceAll` hot path was rewritten as a single-pass
construction. No STL implementation, zlib, expat, libxml or other third-party
source was copied, ported or embedded; everything is built on the C++23
standard library and this project's own headers. The published source total
is 87 files (51 new runtime assertions, 1775 in total).

9.0.0 adds `cppString_view.h` (`cppstr::basic_cppString_view`), one more
header-only file written from scratch: a non-owning read-only view aligned
with `std::basic_string_view`'s C++17/20/23 API surface (range and iterator
construction, observers, modifiers, substr/copy/compare, starts_with/ends_with/
contains, the find family, `<=>` and `==` comparison overloads, `std::hash`
and `std::formatter` specialisations, and `_csv` literals). No STL
implementation or third-party source was copied; the view is built on the
C++23 standard library and the library's own exception types. The published
source total is 83 files (78 new runtime assertions, 1724 in total).

8.1.0 adds `pdf.h` / `pdf.cpp` (`cppstr::pdf`), two more files written from
scratch: a PDF cross-reference reader (classic `xref` table and PDF 1.5
cross-reference streams with compressed object streams), an RFC 1951 inflate
implementation (zlib-wrapped and raw streams), a ToUnicode CMap decoder with
Windows-1252 / UTF-16BE fallbacks, a content-stream text extractor
(`Tj` / `TJ` / `'` / `"` operators with baseline-aware line breaking) and a
serializer that rebuilds the file and its xref table after editing. **No PDF
library, viewer SDK or third-party source was copied, ported or embedded**;
everything is built on the C++23 standard library and this project's own
`cppString.h` binary-safe string. Encrypted documents are detected and
rejected rather than bypassed. The published source total is 82 files (42 new
runtime assertions, 1646 in total).

7.11.0 adds `src/translate_online.cpp` and extends `translate.h` with real
network translation. URL construction, response parsing, HTML entity decoding
and the injectable transport are original code built only on C++23 facilities
and this library's own `csurl` / `json` / `url` / `utf8` headers. No translation
SDK, client library, dictionary corpus or third-party source was copied or
embedded; the service is reached through the project's own HTTP client. The
published source total is 80 files (17 new runtime assertions, 1591 in total).

7.4.0 在 `include/cppString/langcvt/` 下新增四个编译型语言适配器——
`ccvt.h` / `cppcvt.h` / `rustcvt.h` / `c#cvt.h` 与实现 `ccvt.cpp`、
`cppcvt.cpp`、`rustcvt.cpp`、`csharpcvt.cpp`——并在 `langcvt.h` / `langcvt.cpp`
中新增共享编译运行管线（`temp_workspace`、`is_msvc_driver`、`compile_and_run`）。
适配器把用户源码写入临时文件，调用机器上已安装的 C / C++ / Rust / C# 工具链
（通过 PATH 以及 Windows 上文档化的 .NET Framework 安装路径查找），不捆绑、
不下载、不内嵌任何工具链组件。发布源文件总数现为 67 个，全部保持统一的
SPDX 头与版权声明。

7.5.0 新增 `strcct.h` / `strcct.cpp`（`cppstr::strcct`，"stringconcept" 模块）：
描述字符串类类型的编译期概念、配套变量模板、`char_t` 别名与概念约束的
`concat` / `join` / `to_view` / `byte_size` 工具，仅基于 C++23 标准库实现
（本地套件新增 49 项编译期 `static_assert` 与 14 项运行期断言）。7.5.1 在
同两个文件中继续扩充 12 个概念、配套 `is_*_v` 与 `is_empty` 工具，新增 80 项
编译期 `static_assert` 与 5 项运行期断言（运行期断言共 1374 项）。发布源文件
总数仍为 69 个——7.5.1 未新增模块或文件，全部保持统一的 SPDX 头与版权声明。

7.6.0 新增 `excel.h` / `excel.cpp`（`cppstr::excel`，.xlsx 工作簿支持）：
自研 ZIP 读取器（stored + RFC 1951 DEFLATE、中央目录、Huffman 解码）、精简
OOXML XML 层（共享字符串、内联字符串、数字、布尔、公式）以及使用 stored
ZIP 条目 + 本项目 `checksum.h` 的 CRC-32 写出的 OOXML 生成器。**没有复制、
下载、内嵌或链接任何 ZIP / XML / 表格库源码**，仅使用 C++23 标准库与本项目
自身头文件（`checksum.h`、`csv.h`、`file.h`）。发布源文件总数现为 71 个
（本地套件新增 38 项运行期断言，共 1412 项）。

7.6.1 是缺陷修复版本，只改动 `excel.cpp`（不新增文件、库或下载内容）：
更严格的 `parse_ref` / `column_index` 范围检查、ZIP 条目读取时的 CRC-32
校验、自研 inflate 的解压大小上限、精简 XML 层的属性/元素边界检查以及
classic locale 数值解析。所有修复均依照 RFC 1951 / PKWARE APPNOTE /
OOXML 规范独立编写；本地套件新增 11 项运行期断言（共 1423 项）。

7.6.2 是对同一 `excel.cpp` 的性能优化版本（不新增文件、无外部代码）：
工作表序列化与 CSV 导出改为单遍有序映射遍历（不再逐格树查找）、A1 引用
直接写入输出缓冲、`Sheet::set` 改用 `insert_or_assign`、XML 属性查找
避免复制开始标签前缀。所有改动均独立编写且保持原有行为；发布源文件总数
仍为 71 个（本地套件新增 11 项运行期断言，共 1434 项）。

7.7.0 新增 `wpsword.h` / `wpsword.cpp`（`cppstr::wpsword`），两个文件均依照
公开的 PKWARE APPNOTE、RFC 1951 与 ECMA-376 WordprocessingML 规范独立编写。
ZIP 目录读取、inflate 解码、CRC 校验、XML 扫描、实体解码与文档模型均为原创代码；
项目内仅依赖本库的 `checksum.h` 和 `file.h`。没有复制或嵌入任何文档处理库、
WPS / 微软源码、示例文档正文或第三方代码；离线测试自行构造最小 stored-ZIP
样本。发布源文件总数为 73 个（本地套件新增 42 项运行期断言，共 1476 项）。

7.8.0 新增 `markdown.h` / `markdown.cpp`（`cppstr::markdown`），同样为本项目
独立编写。块级 / 行内解析器、HTML 与 Markdown 渲染器以及可选的 `from_wpsword`
桥接均为原创实现，仅依赖 C++23 标准库与本库自身头文件；没有复制、下载或嵌入
任何 Markdown 解析器、渲染器、语法表或第三方源码。发布源文件总数为 75 个
（本地套件新增 36 项运行期断言，共 1512 项）。

7.9.0 新增 `translate.h` / `translate.cpp`（`cppstr::translate`），同样为本项目
独立编写。词表、分词、空格规则、语言检测与 TSV 处理均为原创实现，仅依赖 C++23
标准库与本库自身头文件；没有复制、下载或嵌入任何翻译语料、词典、短语表或第三方
源码，内置数据只是少量手写日常词汇。可选的后端回调只调用用户自行提供的函数，
模块本身不联网。发布源文件总数为 77 个（本地套件新增 34 项运行期断言，
共 1546 项）。

7.10.0 新增 `coloroutput.h` / `coloroutput.cpp`（`cppstr::coloroutput`），同样
为本项目独立编写。SGR 序列构造、颜色表、数值钳制、`NO_COLOR` / `FORCE_COLOR`
处理与 Windows 虚拟终端设置均为原创实现，仅依赖 C++23 标准库与本库自身头文件；
没有复制或嵌入任何终端库、颜色表或第三方源码。发布源文件总数为 79 个
（本地套件新增 23 项运行期断言，共 1569 项）。

7.10.1 是修 bug 补丁，只修改 `src/translate.cpp` 与 `src/coloroutput.cpp`：
修正翻译模块的 Auto 语言中转、TSV 分隔符校验与内联标点空格规则，并把彩色
模块中不安全的 `getenv` 调用换成 `_dupenv_s`。没有新增或删除源文件，也没有
引入第三方代码。发布源文件总数仍为 79 个（新增 5 项运行期断言，共 1574 项）。

8.0.0 将核心类更名为 `cppstr::basic_cppString<CharT, Traits, Allocator>`，
并提供标准风格别名（`cppString`、`wcppString`、`u8cppString`、
`u16cppString`、`u32cppString`）。通用主模板是独立编写的头文件实现，涵盖
可移植的字符串核心操作；`char` 特化是原有实现迁移到新名称，并补充标准
成员类型别名。未复制任何第三方代码、标准库实现或生成源码。发布源文件总数
仍为 80 个（新增 13 项运行期断言，共 1604 项）。

7.11.0 新增 `src/translate_online.cpp` 并扩展 `translate.h`，接入真正的联网
翻译。URL 构造、响应解析、HTML 实体解码与可注入传输层均为原创实现，仅依赖
C++23 标准库与本库自身的 `csurl` / `json` / `url` / `utf8` 头文件；没有复制或
嵌入任何翻译 SDK、客户端库、词典语料或第三方源码，服务调用走项目自带 HTTP
客户端。发布源文件总数为 80 个（新增 17 项运行期断言，共 1591 项）。

The 7.2.0 release promotes the previous `7.2.0-snapshot` to an official
release. It only finalizes version metadata: `CPPSTRING_VERSION` is the plain
semver string `7.2.0`, matching CMake's numeric project version `7.2.0`.
No source file was added, removed or modified in this line, and all SPDX
headers and copyright notices remain unchanged. The unpublished test harness
gained one prerelease-aware assertion during the snapshot phase
(1292 total).

7.2.0 正式版由 `7.2.0-snapshot` 转正而来，仅最终确定版本元数据：
`CPPSTRING_VERSION` 为正式 semver 串 `7.2.0`，与 CMake 数字工程版本
`7.2.0` 一致。本开发线没有新增、删除或修改任何源码文件，所有 SPDX 头与
版权声明保持不变。未入库的测试套件在快照阶段新增了 1 项预发布感知断言
（共 1292 项）。

The 7.1.1 release only relocates the four `langcvt` public headers from
`include/langcvt/` to `include/cppString/langcvt/` so that consumers use the
same `<cppString/langcvt/...>` spelling as the rest of the library. No source
file was added or removed, no implementation changed, and all SPDX headers and
copyright notices remain intact. The test harness was updated for the new
include paths but is still not published.

7.1.1 仅将四个 `langcvt` 公开头文件从 `include/langcvt/` 移到
`include/cppString/langcvt/`，让消费者与其他模块一样使用
`<cppString/langcvt/...>` 写法。没有增删源文件，实现未改动，所有 SPDX 头与
版权声明保持不变。测试文件同步更新包含路径但仍不入库。

The 7.1.0 release adds eight files under the new `cppString/langcvt/` header
group and the `src/` implementation tree: `langcvt.h`, `pycvt.h`, `Javacvt.h`, `jscvt.h`
and their four `.cpp` counterparts. The adapters are written from scratch on
top of this project's own `cppstr::exec::invoke()`; no Python, Java or
Node.js source, runtime, wrapper library or bundled binary was copied. Python
and JavaScript are passed to the user's interpreter as a single argv element;
Java source is written to a uniquely named temporary `.java` file and launched
through the documented Java 11+ source-file mode. The published source total is
now 57 files, all with the same SPDX header and copyright notice.

7.1.0 新增 `cppString/langcvt/` 头文件组与对应实现共 8 个文件：`langcvt.h`、`pycvt.h`、
`Javacvt.h`、`jscvt.h` 及四个同名 `.cpp`。适配器完全基于本项目自有的
`cppstr::exec::invoke()` 编写，未复制 Python、Java 或 Node.js 的源码、运行时、
封装库或二进制。Python 与 JavaScript 源码作为单个 argv 参数交给用户机器上的
解释器；Java 源码写入唯一命名的临时 `.java` 文件，并使用公开的 Java 11+
单文件源码启动方式执行。发布源文件总数现为 57 个，全部保持统一的 SPDX 头与
版权声明。

## Public standards, not copied code / 依据的公开标准

Some functions implement well-known, publicly documented algorithms and data
formats. The constants, tables and rule descriptions come from published
standards or are mathematical facts; **the code implementing them is written
independently for this project**:

| Area | Reference |
| --- | --- |
| MD5 / SHA-256 / HMAC | RFC 1321, FIPS 180-4, RFC 2104 |
| CRC-32 / Adler-32 / FNV-1a | RFC 1950, public-domain definitions |
| Base32 / Base64 / Base64URL / hex / radix | RFC 4648, public-domain definitions |
| URI parsing and resolution | RFC 3986, RFC 1123 |
| CSV | RFC 4180 |
| JSON, Pointer, Patch, Merge Patch | RFC 8259, RFC 6901, RFC 6902, RFC 7386 |
| Date and time | ISO 8601, RFC 3339, proleptic Gregorian calendar |
| UUID v4 | RFC 4122 |
| Regular-expression grammar | ECMA-262 / POSIX ERE via the standard library |
| Process / command execution | Win32 CreateProcess / pipes / job objects, POSIX fork / execvp / poll, PowerShell `-EncodedCommand` |
| UTF-8, normalization, East Asian width | The Unicode Standard |
| INI, TOML, tables, ANSI escapes | INI: de-facto format; TOML 1.0 specification (toml.io) |
| Levenshtein, Dice, Soundex, Luhn, ROT13/Caesar, Morse | Long-standing public-domain algorithms |

The only text reproduced verbatim is the **MIT license template** itself (in
`LICENSE` and in each file header). MIT explicitly permits this, and keeping
the notice intact is a condition of the license.

唯一原样引用的文本是 MIT 许可模板（许可本身要求保留该声明），这不构成代码抄袭。

## Re-checking / 复核方法

```
# no third-party authorship markers
grep -RniE "adapted from|based on|ported from|taken from|@author|copyright \(c\) (?!2025)" include/cppString src

# every published file declares the same license
grep -RL "SPDX-License-Identifier: MIT" include/cppString src
```

This document is a technical provenance statement, not legal advice. It
records what was written, what was audited, and which public specifications
the implementations follow, so downstream packagers (including vcpkg
reviewers) can verify the claim themselves.

本文档是技术性的来源说明而非法律意见，记录了编写方式、审查范围与所遵循的
公开规范，便于下游打包方（含 vcpkg 审核）自行复核。
