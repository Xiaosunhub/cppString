# cppString

A modern C++23 string utility library — a `std::string`-compatible core class
(`CESL::cppString`) plus a collection of focused helper modules for UTF-8,
encoding, data exchange (JSON / CSV / INI / TOML / URI), HTTP web reading, internationalization,
validation, paths, checksums, versioning, formatting, terminal output,
binary parsing, file system operations, regular expressions, date/time,
external command execution, cross-language code execution, classic string
algorithms, compile-time string concepts, Excel (.xlsx) workbooks,
WPS Writer / Word (.docx) document parsing, Markdown reading / rendering,
PDF reading / editing, `std::string_view`-aligned non-owning string
views, ZIP container handling, XML parsing, and everyday text work.

一个现代 C++23 字符串工具库：与 `std::string` 对齐的核心类 `CESL::cppString`，
外加 UTF-8、编解码、数据交换（JSON / CSV / INI / TOML / URI）、网页读取、国际化处理、
校验、路径、哈希、语义化版本、格式化、终端输出、二进制解析、
文件系统操作、正则表达式、日期时间、外部命令执行、跨语言代码执行、
经典字符串算法、编译期字符串概念、Excel（.xlsx）工作簿、
WPS 文字 / Word（.docx）文档解析、Markdown 读写、离线翻译、PDF 读取编辑、
与 `std::string_view` 对齐的非拥有字符串视图、ZIP 压缩包、XML 解析、文本处理等一系列独立模块。

当前版本：`13.1.0`（通配符匹配、双向映射与令牌桶限流 + structure.txt 结构清单）。
Current release: **13.1.0** — wildcard matching, bimap and token-bucket rate limiter + structure.txt manifest.

> **13.1.0** — three new header-only facilities: `String/wildcard.h`
> (`matches` / `matches_any` / `is_pattern` / `base_path` glob matching with
> optional case folding), `Container/bimap.h` (one-to-one bidirectional map
> that keeps the bijection invariant on replace) and
> `Utility/rate_limiter.h` (thread-safe token bucket with
> `try_consume` / blocking `consume` / refill / reset). The public header
> tree is now documented in the committed `structure.txt` manifest.
> 24 new assertions (1955 total).
>
> **13.1.0** — 新增三个纯头文件设施：`String/wildcard.h`
> （`matches` / `matches_any` / `is_pattern` / `base_path` 通配符匹配，
> 支持大小写折叠）、`Container/bimap.h`（一对一双向映射，替换时自动
> 维持双射不变量）、`Utility/rate_limiter.h`（线程安全令牌桶，
> `try_consume` / 阻塞 `consume` / 补充 / 重置）。公开头文件树现在由
> 入库的 `structure.txt` 结构清单记录。新增 24 项断言（共 1955 项）。
>
> **13.0.0** — the public header tree is expanded to a complete set of 16
> thematic modules (`String`, `Thread`, `Container`, `Algorithm`, `Memory`,
> `IO`, `Data`, `Meta`, `Utility`, `Network`, `Math`, `Time`, `System`,
> `Encoding`, `Crypto`, `Test`) plus four root-level headers
> `<CESL/CESL.h>`, `<CESL/Version.h>`, `<CESL/Config.h>`, `<CESL/Export.h>`.
> `<CESL/CESL.h>` is an on-demand aggregate entry controlled by
> `CESL_WITH_ALL` / `CESL_WITH_<MODULE>`; `Version.h` is the single source of
> truth for `CESL_VERSION_*` macros. New header-only facilities include
> `String` view/format/case/numeric/UTF helpers, `Thread` task queue /
> lazy value / atomic utilities, `Container` fixed_vector / intrusive_list /
> lru_cache / object_pool / slot_map, `Algorithm` numeric & permutation
> helpers, `Memory` arena & scope guard, `IO` binary & memory streams,
> `Data` YAML/JSON helpers, `Meta` concepts / type_list / reflection,
> `Utility` UUID / Result / event / command line, `Network` RAII sockets &
> URL helpers, `Math` vectors / matrix / quaternion, `Time` duration helpers,
> `System` process / environment / dynamic library, `Encoding` base64 / hex /
> URL encoding, pure C++ `Crypto` MD5 / SHA-1 / SHA-256 / CRC-32, and a
> lightweight `Test` runner. All v12 include paths remain compatible.
> 71 new assertions (1931 total).
>
> **13.0.0** — 公开头文件树扩展为 16 个主题模块（`String`、`Thread`、
> `Container`、`Algorithm`、`Memory`、`IO`、`Data`、`Meta`、`Utility`、
> `Network`、`Math`、`Time`、`System`、`Encoding`、`Crypto`、`Test`），
> 并新增四个根级头文件 `<CESL/CESL.h>`、`<CESL/Version.h>`、
> `<CESL/Config.h>`、`<CESL/Export.h>`。`<CESL/CESL.h>` 为按需聚合入口，
> 由 `CESL_WITH_ALL` / `CESL_WITH_<MODULE>` 控制；`Version.h` 统一定义
> `CESL_VERSION_*` 版本宏。新增大量模块功能：String 视图/格式化/大小写/
> 数值转换/UTF、Thread 任务队列/惰性值/原子工具、Container fixed_vector /
> intrusive_list / lru_cache / object_pool / slot_map、Algorithm 数值与排列、
> Memory arena 与作用域守卫、IO 二进制与内存流、Data YAML/JSON 工具、
> Meta concepts / type_list / 反射、Utility UUID / Result / 事件 / 命令行、
> Network RAII 套接字与 URL、Math 向量/矩阵/四元数、Time 时长工具、
> System 进程/环境/动态库、Encoding base64 / hex / URL 编码、纯 C++ 实现的
> Crypto MD5 / SHA-1 / SHA-256 / CRC-32，以及轻量 Test 运行器。
> v12 的所有 include 路径继续兼容。新增 71 项断言（共 1931 项）。
>
> **12.0.0** — the header tree is reorganised into ten thematic directories
> (`String/`, `Thread/`, `Container/`, `Algorithm/`, `Data/`, `Text/`, `IO/`,
> `Document/`, `Meta/`, `Interop/`). Every header keeps a compatibility
> forwarding shim at its old `<CESL/String/xxx.h>` path, so existing includes
> keep working. New `CESL::thread` module (spin lock, latch, barrier,
> semaphore, scoped thread, parallel_invoke). `containers` gains `flat_set`
> and `ring_buffer`; `meta` gains concepts, traits and compile-time helpers;
> `utility` gains a timer, random strings and validation helpers; `async`
> gains `parallel_transform`. All public interfaces stay backward compatible.
>
> **12.0.0** — 头文件树重组为十个主题目录（`String/`、`Thread/`、
> `Container/`、`Algorithm/`、`Data/`、`Text/`、`IO/`、`Document/`、
> `Meta/`、`Interop/`）。每个头文件在原 `<CESL/String/xxx.h>` 路径保留
> 兼容转发头，旧 include 继续可用。新增 `CESL::thread` 模块（自旋锁、
> 闩、屏障、信号量、作用域线程、parallel_invoke）；`containers` 增加
> `flat_set` 与 `ring_buffer`；`meta` 增加 concepts、traits 与编译期工具；
> `utility` 增加计时器、随机字符串与校验助手；`async` 增加
> `parallel_transform`。所有公开接口保持向后兼容。
>
> **11.0.0** — project renamed to **C++ Enhanced Support Library (CESL)**.
> The library, namespace and core class are now `CESL` / `CESL::String`;
> all modules are `CESL::xxx`. Public headers moved to
> `<CESL/String/xxx.h>` (with `langcvt/` underneath). Four new feature
> modules join the family: `async` (thread pool, futures, parallel_for,
> lambda combinators), `containers` (`small_vector`, `flat_map`), `meta`
> (concepts, `type_list`, `fixed_string`, numeric helpers) and `utility`
> (seeded RNG, format/split/join, leveled logger). This is a breaking
> release: update includes and `CESL::` qualifiers to `CESL::`.
> 41 new assertions (1821 total).
>
> **11.0.0** — 项目更名为 **C++ Enhanced Support Library (CESL)**：
> 库、命名空间与核心类改为 `CESL` / `CESL::String`，各模块为 `CESL::xxx`；
> 公开头文件迁至 `<CESL/String/xxx.h>`（`langcvt/` 在其下）。新增四个
> 功能模块：`async`（线程池、future、parallel_for、lambda 组合）、
> `containers`（small_vector、flat_map）、`meta`（concepts、type_list、
> fixed_string、数值工具）、`utility`（种子随机数、format/split/join、
> 分级日志）。破坏性更新：需改 include 路径与 `CESL::` 限定符。新增 41 项断言（共 1821 项）。
>
> **10.0.1** — small patch: `xml::unescape` now accepts zero-padded numeric
> references while keeping XML 1.0 `Char` constraints (NUL, surrogates and
> non-characters stay verbatim) and rejects overflowing references; `zip::read`
> cross-checks the local header name against the central directory entry.
> 5 new assertions (1780 total).
>
> **10.0.1** — 小补丁：`xml::unescape` 支持带前导零的数字引用，同时遵守
> XML 1.0 `Char` 约束（NUL、代理码点与非字符保持原样），溢出引用不再误解析；
> `zip::read` 校验本地头文件名与中央目录条目一致。新增 5 项断言（共 1780 项）。
>
> **10.0.0** — the big overhaul release. Three fronts:
>
> *Core API fixes (breaking).* Characters are textual again: `cppString('x')`
> is a one-character string, `cppString(3, 'x')` repeats, and `s + 'x'`,
> `'x' + s` and `s += 'x'` append the character — the old arithmetic
> conversions that turned `cppString('x')` into `"120"` are gone (char-like
> types are excluded from the numeric constructors and `fromNumber`).
> `cppString(ptr, size)` is now binary-safe: the historical form silently
> truncated at the first NUL because the pointer was strlen-built first.
> Standard-style `starts_with` / `ends_with` aliases join the existing
> predicates, and the primary template gained the same character/repeat
> constructors.
>
> *New modules.* `CESL::zip` (`zip.h` / `zip.cpp`) exposes the previously
> embedded ZIP machinery as a first-class module — central-directory
> reading, CRC-32 verified entry extraction with a decompression-bomb
> guard, stored-entry writing, plus raw RFC 1951 inflate and an RFC 1950
> zlib-wrapper-aware `inflate_zlib`; the excel, wpsword and pdf modules now
> share it (three duplicated implementations removed). `CESL::xml`
> (`xml.h` / `xml.cpp`) is a zero-dependency XML DOM: entities, CDATA,
> comments, PIs, DOCTYPE, self-closing tags, ordered attributes, path /
> descendant queries, pretty serialization and a nesting-depth guard —
> completing the data-exchange family (JSON / TOML / CSV / INI / URI / XML).
>
> *Optimisation.* `replaceAll` was rebuilt as a single-pass construction —
> the old in-place find/replace loop shifted the whole tail on every match
> (O(n²)); the new one is linear (measured 18 ms → <1 ms on a 200 KB text
> with 2000 replacements, byte-identical output). 51 new assertions
> (1775 total).
>
> **10.0.0** — 大版本整改。
>
> *核心 API 修正（破坏性）*。字符回归文本语义：`cppString('x')` 是单字符
> 串，`cppString(3, 'x')` 重复字符，`s + 'x'`、`'x' + s`、`s += 'x'` 追加
> 字符——把 `cppString('x')` 变成 `"120"` 的算术转换已移除（字符类型被排除
> 在数字构造与 `fromNumber` 之外）。`cppString(ptr, size)` 现在二进制安全：
> 旧实现会先按 strlen 构造再截断，遇首个 NUL 即截断。主模板补齐了相同的
> 字符/重复构造，并新增标准风格的 `starts_with` / `ends_with` 别名。
>
> *新模块*。`CESL::zip`（`zip.h` / `zip.cpp`）把原先内嵌的 ZIP 机制提升为
> 独立模块——中央目录读取、CRC-32 校验的条目提取（含解压炸弹防护）、
> stored 条目写入、裸 RFC 1951 inflate 与识别 zlib 封装的 `inflate_zlib`；
> excel、wpsword、pdf 三个模块共用（移除了三份重复实现）。`CESL::xml`
> （`xml.h` / `xml.cpp`）是零依赖 XML DOM：实体、CDATA、注释、PI、DOCTYPE、
> 自闭合标签、保序属性、路径/后代查询、pretty 序列化与嵌套深度防护——
> 补齐数据交换格式家族（JSON / TOML / CSV / INI / URI / XML）。
>
> *优化*。`replaceAll` 重写为单趟构造——旧的原地查找/替换循环每次匹配都要
> 搬移整个尾部（O(n²)），新实现为线性（200 KB 文本 2000 处替换实测
> 18 ms → <1 ms，输出逐字节一致）。新增 51 项断言（共 1775 项）。
>
> **9.0.0** — new `cppString_view` module: `CESL::basic_cppString_view
<CharT, Traits>` is a non-owning, read-only view over a contiguous character
sequence, modelled on `std::basic_string_view` and aligned with the C++17/20/23
API surface — construction from pointers, pointer+count, iterator pairs, any
borrowed contiguous range (cppString, std::string, std::vector<CharT>, ...) and
std::basic_string_view; the full observer set (`size`/`empty`/`data`/`at`,
`front`/`back`, `remove_prefix`/`remove_suffix`, `swap`); `substr`, `copy` and
five `compare` overloads; C++20 `starts_with` / `ends_with` and C++23
`contains`; the complete `find` family with three overloads each; `==` and
`<=>` comparisons against views and plain C strings in both directions;
`std::hash` and `std::formatter` specialisations; and `_csv` user-defined
literals in `CESL::string_view_literals` mirroring `std`'s `"sv"`. Aliases
`cppString_view`, `wcppString_view`, `u8cppString_view`, `u16cppString_view`
and `u32cppString_view` mirror the core-class alias family. Bounds errors throw
`CESL::Index_Out_Of_Range` like the rest of the library, and the module is
fully header-only. 78 new assertions (1724 total).
>
> **9.0.0** — 新增 `cppString_view` 模块：`CESL::basic_cppString_view
<CharT, Traits>` 是对齐 `std::basic_string_view` 的非拥有只读视图，覆盖
C++17/20/23 的 API 面——支持从指针、指针+长度、迭代器对、任意 borrowed
连续范围（cppString、std::string、std::vector<CharT> 等）以及
std::basic_string_view 构造；完整的观测器（`size`/`empty`/`data`/`at`、
`front`/`back`、`remove_prefix`/`remove_suffix`、`swap`）；`substr`、`copy`
与五个 `compare` 重载；C++20 `starts_with` / `ends_with` 与 C++23
`contains`；完整的 `find` 家族（各三种重载）；针对视图与 C 字符串的双向
`==` / `<=>` 比较；`std::hash` 与 `std::formatter` 特化；并在
`CESL::string_view_literals` 中提供与 std `"sv"` 对应的 `_csv` 字面量。
别名 `cppString_view`、`wcppString_view`、`u8cppString_view`、
`u16cppString_view`、`u32cppString_view` 与核心类的别名族一一对应。
越界错误与其余模块一致抛出 `CESL::Index_Out_Of_Range`，整个模块为
纯头文件实现。新增 78 项断言（共 1724 项）。
>
> **8.1.0** — new `CESL::pdf` module: read and edit PDF documents with no
> third-party dependencies. The parser understands the classic `xref` table
> and the PDF 1.5 cross-reference *stream* (including compressed object
> streams), inflates FlateDecode payloads with a built-in RFC 1951
> implementation (zlib-wrapped and raw streams both accepted), walks the page
> tree and extracts text from content streams (`Tj` / `TJ` / `'` / `"`).
> Strings are decoded through the font's ToUnicode CMap when present — CJK
> PDFs from WPS Office work out of the box — otherwise via a built-in
> Windows-1252 mapping, and UTF-16BE strings with a BOM are recognised
> directly. Text lines follow the baseline y coordinate, so per-glyph
> positioning as produced by WPS still yields clean lines. The whole
> indirect-object graph is exposed for editing: dictionaries, arrays, streams
> and references can be inspected and modified, new objects and text pages
> can be appended, document info entries can be changed, and `save()`
> serializes everything back to a valid PDF with a freshly built xref table.
> Encrypted PDFs throw `Invalid_Format`. Verified against a WPS-produced PDF:
> full Chinese form text extracted, pages appended and round-tripped through
> `save()` / `parse()`. 42 new assertions (1646 total).
>
> **8.1.0** — 新增 `CESL::pdf` 模块：零第三方依赖地读取与编辑 PDF 文档。
> 解析器支持经典 `xref` 表和 PDF 1.5 交叉引用流（含压缩对象流），内置
> RFC 1951 实现解压 FlateDecode 载荷（兼容 zlib 封装与裸 deflate 流），
> 遍历页面树并从内容流（`Tj` / `TJ` / `'` / `"`）提取文本。字符串解码优先走
> 字体 ToUnicode CMap——WPS Office 生成的中文 PDF 开箱即用——否则退回内置
> Windows-1252 映射，带 BOM 的 UTF-16BE 字符串直接识别。文本按基线 y 坐标
> 分行，WPS 的逐字符定位仍能输出整齐的行。整个间接对象图开放编辑：字典、
> 数组、流与引用均可查看修改，可追加新对象与文本页，可修改文档信息项，
> `save()` 重建交叉引用表并序列化回合法 PDF。加密 PDF 抛出
> `Invalid_Format`。已用 WPS 生成的 PDF 实测：完整提取中文表单文本，
> 追加页面并经 `save()` / `parse()` 往返校验。新增 42 项断言（共 1646 项）。
>
> **8.0.0** — the core class is now `CESL::basic_cppString<CharT, Traits,
> Allocator>`, mirroring `std::basic_string`. The historical API lives in the
> explicit `char` specialisation and is exposed through
> `using cppString = basic_cppString<char>;` plus `wcppString`, `u8cppString`,
> `u16cppString` and `u32cppString`. Standard-style member typedefs
> (`value_type`, `traits_type`, `allocator_type`, `size_type`, `difference_type`,
> `string_type`, `view_type`, `iterator`, `npos`, ...) are available on every
> instantiation. The generic primary template is header-only and supports the
> portable core (construction, iteration, append/insert/erase, find/substr,
> case/trim, split, stream I/O, `std::hash` and `std::formatter`) for wide and
> UTF character types; existing code using `CESL` keeps compiling
> unchanged. 13 new assertions (1604 total).
>
> **8.0.0** — 核心类改为 `CESL::basic_cppString<CharT, Traits, Allocator>`，
> 与 `std::basic_string` 对齐。原有完整 API 位于 `char` 显式特化，并通过
> `using cppString = basic_cppString<char>;` 暴露；同时提供 `wcppString`、
> `u8cppString`、`u16cppString`、`u32cppString`。各实例化均带有标准风格的
> 成员类型别名（`value_type`、`traits_type`、`allocator_type`、`size_type`、
> `difference_type`、`string_type`、`view_type`、`iterator`、`npos` 等）。
> 通用主模板为头文件实现，宽字符与 UTF 字符类型可直接使用构造、迭代、
> 拼接/插入/删除、查找/子串、大小写/修剪、切分、流输入输出、`std::hash`
> 与 `std::formatter` 等核心能力；旧代码中的 `CESL` 无需修改。
> 新增 13 项断言（共 1604 项）。
>

> **7.11.0** — extends `translate` with real network translation. The built-in
> dictionary stays offline and tiny, but `online_translate` / `online_lookup`
> send the whole text (not individual words) to public MyMemory or Google
> endpoints through the existing `csurl` client, so full sentences translate
> naturally. `OnlineOptions::fetch` can inject a custom transport (the test
> suite uses it to stay offline), responses are parsed without third-party
> code, HTML entities are decoded, and `enable_online` wires the service into
> `Translator` with automatic dictionary fallback on failure. Verified live:
> 「今天天气很好，我们去公园吧。」→ "The weather is nice today. Let's go to
> the park." 17 new assertions (1591 total).
>
> **7.11.0**：翻译模块接入真正的联网翻译。内置词典仍保持离线且精简，
> `online_translate` / `online_lookup` 通过既有 `csurl` 客户端把**整段文本**
> （不是逐个单词）发给公开的 MyMemory 或 Google 接口，因此整句翻译自然流畅。
> `OnlineOptions::fetch` 可注入自定义传输层（测试借此保持离线），响应解析与
> HTML 实体解码均为原创代码；`enable_online` 把在线服务接入 `Translator`，
> 失败时自动回退内置词典。已实测：「今天天气很好，我们去公园吧。」→
> "The weather is nice today. Let's go to the park." 新增 17 项断言（共 1591 项）。
>

> **7.10.1** — fixes several edge cases found after 7.10.0: `Auto -> Auto`
> translation now pivots through English for Japanese/Korean and other
> non-Chinese scripts instead of doing nothing; dictionary entries containing
> TSV separators are rejected so `dump_tsv` / `load_tsv` stay lossless;
> inline punctuation no longer invents spaces inside unknown words; and the
> colour module reads environment flags without MSVC unsafe warnings. 5 new
> assertions (1574 total).
>
> **7.10.1**：修复 7.10.0 之后发现的若干边界问题：`Auto -> Auto` 翻译对日语、
> 韩语等非中文文字改为经英文中转，不再无输出；含 TSV 分隔符的词条被拒绝，
> 保证 `dump_tsv` / `load_tsv` 无损；未知单词中的内联标点不再被插入多余空格；
> 彩色模块读取环境变量不再触发 MSVC 不安全警告。新增 5 项断言（共 1574 项）。
>

> **7.10.0** — adds `coloroutput.h` / `coloroutput.cpp`
> (`CESL::coloroutput`): high-level ANSI SGR output for console
> applications. Named colours, backgrounds, styles, 256-colour and truecolor
> RGB helpers wrap text with a trailing reset; `NO_COLOR` / `FORCE_COLOR`
> and a runtime switch disable colour cleanly, and a Windows helper enables
> virtual-terminal processing. It complements `ansi.h`, which handles
> stripping, display width and padding of already-coloured text. 23 new
> assertions (1569 total).
>
> **7.10.0**：新增 `coloroutput.h` / `coloroutput.cpp`
> （`CESL::coloroutput`），面向命令行程序的高层 ANSI SGR 彩色输出。
> 命名颜色、背景、样式、256 色与真彩 RGB 帮助函数在文本两侧自动加上
> SGR 前缀与复位；`NO_COLOR` / `FORCE_COLOR` 与运行时开关可干净地关闭
> 颜色，Windows 下另有启用虚拟终端处理的辅助函数。它与负责剥离转义序列、
> 计算显示宽度与对齐的 `ansi.h` 分工互补。新增 23 项断言（共 1569 项）。
>

> **7.9.0** — adds `translate.h` / `translate.cpp` (`CESL::translate`): an
> offline, dictionary-driven translator. A hand-written Chinese/English table
> (with the reverse direction derived from the same data) covers everyday
> words, phrases and punctuation; longest-match segmentation, case-aware
> Latin matching, language detection by script and sensible spacing keep the
> output readable. Custom dictionaries add any other language pair, an
> optional backend callback can delegate to an online service, and TSV
> load/dump makes dictionaries easy to maintain. No network access is done by
> the module itself. 34 new assertions (1546 total).
>
> **7.9.0**：新增 `translate.h` / `translate.cpp`（`CESL::translate`），离线
> 词典驱动的翻译模块。手写中英词表（反向词条由同一份数据生成）覆盖日常词汇、
> 短语与标点；最长匹配分词、拉丁文大小写匹配、按文字系统检测语言与合理空格
> 规则让输出自然可读。自定义词典可支持任意语言对，可选的后端回调能转交在线
> 服务，TSV 读写方便维护词典。模块本身不联网。新增 34 项断言（共 1546 项）。
>

> **7.8.0** — adds `markdown.h` / `markdown.cpp` (`CESL::markdown`): a
> dependency-free CommonMark-flavoured reader and renderer. Blocks cover ATX
> headings, paragraphs, fenced code, block quotes, bullet / ordered lists,
> GFM pipe tables and horizontal rules; inlines cover emphasis, strong
> emphasis, code spans, links, images, escapes and soft breaks. Documents
> render to HTML, normalized Markdown or plain text. `from_wpsword` converts
> a parsed WPS / Word document into the same block model, so document input
> can flow straight into Markdown output. 36 new assertions (1512 total).
>
> **7.8.0**：新增 `markdown.h` / `markdown.cpp`（`CESL::markdown`），无第三方
> 依赖的 CommonMark 风格读写模块。块级支持 ATX 标题、段落、围栏代码、引用、
> 无序 / 有序列表、GFM 管道表格与分隔线；行内支持强调、加粗、代码段、链接、
> 图片、转义与软换行。文档可渲染为 HTML、规范化 Markdown 或纯文本。
> `from_wpsword` 把已解析的 WPS / Word 文档转换为同一套块模型，文档输入可直接
> 流向 Markdown 输出。新增 36 项断言（共 1512 项）。
>

> **7.7.0** — adds `wpsword.h` / `wpsword.cpp` (`CESL::wpsword`): read WPS
> Writer / Word OOXML documents in memory or from disk. The reader handles the
> ZIP central directory, stored and deflate entries, CRC-32 verification and
> character entities; it extracts body paragraphs and tables in document
> order with bold / italic / underline runs, heading / quote / list / code
> styles, tabs and line breaks. `Document::to_text()` and `to_markdown()`
> provide plain-text and GFM output, so WPS documents can be fed directly
> into the rest of the library. Legacy binary `.doc` / `.wps` (OLE2) files
> throw `Invalid_Format` with a descriptive message. 42 new assertions
> (1476 total).
>
> **7.7.0**：新增 `wpsword.h` / `wpsword.cpp`（`CESL::wpsword`），支持在内存
> 或从磁盘读取 WPS 文字 / Word 的 OOXML 文档。读取器覆盖 ZIP 中央目录、stored
> 与 deflate 条目、CRC-32 校验和字符实体；按文档顺序提取正文段落与表格，
> 保留粗体 / 斜体 / 下划线文本片段、标题 / 引用 / 列表 / 代码样式、制表符
> 和换行。`Document::to_text()` 与 `to_markdown()` 分别输出纯文本和 GFM
> Markdown，便于把 WPS 文档直接接入其它模块。旧版二进制 `.doc` / `.wps`
> （OLE2）会抛出带说明的 `Invalid_Format`。新增 42 项断言（共 1476 项）。
>

> **7.6.2** — performance tuning release (no new files or modules; all
> results are behavior-preserving and covered by the same test suite):
> - `Workbook::dump` builds each worksheet by walking the ordered cell map
>   once (the previous code performed a tree lookup for every populated
>   position), writes A1 references directly into the output buffer and
>   reserves the XML string up front.
> - `Sheet::to_csv` fills its rows from one ordered map walk as well.
> - `Sheet::set` uses a single-tree-descent `insert_or_assign` instead of
>   default-constructing and then assigning.
> - The XML attribute lookup no longer copies the start-tag prefix into a
>   temporary buffer for every cell.
> On a 3000x8 sparse sheet (min of 10 runs): dump 19 -> 8 ms, parse
> 40 -> 17 ms, to_csv 15 -> 7 ms, from_csv 21 -> 11 ms — roughly 2x across
> the board. 11 new assertions (1434 total).
>
> **7.6.2**：性能优化版本（不新增文件或模块；全部改动保持行为不变，由
> 同一套测试覆盖）：
> - `Workbook::dump` 按有序单元格映射单遍生成工作表（旧实现对每个已填充
>   位置做一次树查找），A1 引用直接写入输出缓冲并预留 XML 容量。
> - `Sheet::to_csv` 同样改为单遍有序映射填充。
> - `Sheet::set` 用单次树下降的 `insert_or_assign` 替代先默认构造再赋值。
> - XML 属性查找不再为每个单元格复制开始标签前缀到临时缓冲。
> 在 3000x8 稀疏工作表上（10 次取最小值）：dump 19 -> 8 ms、parse
> 40 -> 17 ms、to_csv 15 -> 7 ms、from_csv 21 -> 11 ms——整体约 2 倍。
> 新增 11 项断言（共 1434 项）。
>
> **7.6.1** — bug-fix release (no new files or modules):
> - `excel::parse_ref` no longer leaks `std::out_of_range` on absurd row
>   numbers and now enforces the sheet limits (max row 1048576, max column
>   XFD); `excel::column_index` gained the symmetric 16384-column check.
> - `excel::Workbook::parse` now validates the CRC-32 recorded in the ZIP
>   central directory, so corrupt entries fail with `Invalid_Format`
>   instead of returning silent damage.
> - `excel` inflate gained a decompression-size cap taken from the ZIP
>   entry metadata (decompression-bomb guard).
> - Attribute and element lookup in the minimal XML layer are now
>   boundary-checked: looking up attribute `m` no longer matches `cm=`,
>   `<v` no longer matches `<value`, and self-closing tags such as
>   `<f t="shared"/>` no longer scan past their element for a close tag.
> - Numeric cells and shared-string indices parse through classic-locale
>   helpers, independent of the global locale; empty `<v>` values no
>   longer silently read as 0 / shared-string index 0.
> 11 new assertions (1423 total).
>
> **7.6.1**：缺陷修复版本（不新增文件或模块）：
> - `excel::parse_ref` 不再让荒谬行号泄漏 `std::out_of_range`，并强制
>   工作表上限（最大行 1048576、最大列 XFD）；`excel::column_index`
>   补上对称的 16384 列上限检查。
> - `excel::Workbook::parse` 现在校验 ZIP 中央目录记录的 CRC-32，损坏
>   条目会抛 `Invalid_Format`，不再静默返回坏数据。
> - `excel` 的 inflate 增加基于 ZIP 条目元数据的解压大小上限
>   （解压炸弹防护）。
> - 精简 XML 层的属性/元素查找加入边界检查：查属性 `m` 不再误中
>   `cm=`，`<v` 不再误中 `<value`，`<f t="shared"/>` 等自闭合标签
>   也不再越过元素边界寻找闭合标签。
> - 数字单元格与共享字符串索引改用 classic locale 辅助解析，不再受
>   全局 locale 影响；空 `<v>` 不再静默读作 0 / 共享字符串索引 0。
> 新增 11 项断言（共 1423 项）。
>
> **7.6.0** — adds `excel.h` / `excel.cpp` (`CESL::excel`): a
> dependency-free Excel `.xlsx` module. Reads OOXML packages through an
> in-house ZIP reader (stored + DEFLATE, central directory) and a minimal XML
> layer — shared strings with rich-text runs, inline strings, numbers,
> booleans, formula definitions and cached results. Writes minimal OOXML
> packages (inline strings, stored ZIP entries with CRC-32 from `checksum.h`)
> that open in Excel / LibreOffice. Provides a sparse `Sheet` / `Workbook`
> model, A1 reference helpers (`column_name`, `column_index`, `parse_ref`,
> `format_ref`), CSV import/export via `csv::parse_rows` / `write_rows`, and
> `load` / `save` file wrappers. ZIP64 and encrypted packages are out of
> scope. 38 new assertions (1412 total).
>
> **7.6.0**：新增 `excel.h` / `excel.cpp`（`CESL::excel`）：无第三方依赖的
> Excel `.xlsx` 模块。通过自研 ZIP 读取器（stored + DEFLATE、中央目录）与
> 精简 XML 层读取 OOXML 包——共享字符串（含富文本片段）、内联字符串、数字、
> 布尔、公式定义与缓存结果。写出最小 OOXML 包（内联字符串、stored ZIP
> 条目 + 复用 `checksum.h` 的 CRC-32），Excel / LibreOffice 可直接打开。
> 提供稀疏的 `Sheet` / `Workbook` 模型、A1 引用工具（`column_name`、
> `column_index`、`parse_ref`、`format_ref`）、基于 `csv::parse_rows` /
> `write_rows` 的 CSV 导入导出与 `load` / `save` 文件接口。不支持 ZIP64
> 与加密包。新增 38 项断言（共 1412 项）。
>
> **7.5.1** — expands `CESL::strcct` with 12 more concepts and matching
> `is_*_v` traits (no new module or files): finer character classifications
> (`wide_char_type`, `unicode_unit_type`, `plain_char_type`), container
> protocols (`indexable_string`, `resizable_string`, `clearable_string`,
> `substring_provider`, `findable_string`, `plus_assignable`) and ownership /
> conversion semantics (`owning_string`, `c_string_like`,
> `string_constructible_from<S, T>`), plus a constrained `is_empty(s)`
> helper (constexpr for literals and views). `c_string_like` deliberately
> accepts `CESL` through its explicit `operator const char*()`. 80 new
> compile-time `static_assert`s and 5 runtime assertions (1374 runtime
> assertions total).
>
> **7.5.1**：`CESL::strcct` 扩充 12 个概念与配套 `is_*_v` 变量模板（不新增
> 模块或文件）：更细的字符分类（`wide_char_type`、`unicode_unit_type`、
> `plain_char_type`）、容器协议（`indexable_string`、`resizable_string`、
> `clearable_string`、`substring_provider`、`findable_string`、
> `plus_assignable`）与所有权/转换语义（`owning_string`、`c_string_like`、
> `string_constructible_from<S, T>`），另加受约束的 `is_empty(s)` 工具
> （字面量与视图可用于编译期）。`c_string_like` 刻意接受 `CESL` 的
> 显式 `operator const char*()`。新增 80 项编译期 `static_assert` 与 5 项
> 运行期断言（运行期断言共 1374 项）。
>
> **7.5.0** — adds `strcct.h` / `strcct.cpp` (`CESL::strcct`), the
> "stringconcept" module: compile-time concepts describing string-like types
> (`char_type`, `byte_char_type`, `byte_range`, `string_like`,
> `string_object_like`, `string_view_like`, `appendable`, `stream_outputable`,
> `stream_inputable`, `to_string_convertible`), matching variable templates
> (`is_string_like_v`, `is_string_view_like_v`, ...) and the alias
> `char_t`, plus generic runtime helpers constrained by them — `concat`
> (join any number of `string_like` parts), `join` (with a separator),
> `to_view` (read-only `std::string_view`, trailing NUL of a literal dropped)
> and `byte_size`. Works with `std::string`, `std::string_view`,
> `CESL`, `std::vector<char>`, `std::array<char, N>` and string
> literals; `std::wstring` / wide characters are deliberately outside the
> byte-oriented domain. 63 new checks: 49 compile-time `static_assert`s and
> 14 runtime assertions (1369 runtime assertions total).
>
> **7.5.0**：新增 `strcct.h` / `strcct.cpp`（`CESL::strcct`），即
> "stringconcept" 模块：描述字符串类类型的编译期概念（`char_type`、
> `byte_char_type`、`byte_range`、`string_like`、`string_object_like`、
> `string_view_like`、`appendable`、`stream_outputable`、`stream_inputable`、
> `to_string_convertible`），配套的变量模板（`is_string_like_v`、
> `is_string_view_like_v` 等）与别名 `char_t`，以及由概念约束的运行期
> 泛型工具——`concat`（拼接任意多个 `string_like` 实参）、`join`（带分隔符）、
> `to_view`（只读 `std::string_view`，字面量末尾 NUL 不计入）与 `byte_size`。
> 支持 `std::string`、`std::string_view`、`CESL`、`std::vector<char>`、
> `std::array<char, N>` 与字符串字面量；`std::wstring` 等宽字符类型刻意
> 排除在字节域之外。新增 63 项检查：49 项编译期 `static_assert` 与 14 项运行期
> 断言（运行期断言共 1369 项）。
>
> **7.4.0** — adds `<cppString/langcvt/ccvt.h>`, `<cppString/langcvt/cppcvt.h>`,
> `<cppString/langcvt/rustcvt.h>` and `<cppString/langcvt/c#cvt.h>`
> (`CESL::ccvt`, `CESL::cppcvt`, `CESL::rustcvt`, `CESL::csharpcvt`).
> Each adapter writes the source to a unique temporary file, compiles it with
> the first available driver (cc / gcc / clang / cl, c++ / g++ / clang++ / cl,
> rustc, csc / mcs — including the .NET Framework install path on Windows) and
> runs the produced binary; a failing compilation is reported through the
> returned `Result` with the diagnostics. `langcvt` also exposes the shared
> pipeline (`temp_workspace`, `is_msvc_driver`, `compile_and_run`). 17 new
> assertions (1356 total).
>
> **7.4.0**：新增 `<cppString/langcvt/ccvt.h>`、`<cppString/langcvt/cppcvt.h>`、
> `<cppString/langcvt/rustcvt.h>` 与 `<cppString/langcvt/c#cvt.h>`
> （`CESL::ccvt`、`CESL::cppcvt`、`CESL::rustcvt`、`CESL::csharpcvt`）。
> 每个适配器把源码写入唯一临时文件，用首个可用的编译器驱动（cc / gcc / clang / cl、
> c++ / g++ / clang++ / cl、rustc、csc / mcs——Windows 上额外探测 .NET Framework
> 安装路径）编译并运行产物；编译失败通过返回的 `Result` 携带诊断信息。`langcvt`
> 同时公开共享管线（`temp_workspace`、`is_msvc_driver`、`compile_and_run`）。
> 新增 17 项断言（共 1356 项）。
>
> **7.3.0** — adds `algorithm.h` / `algorithm.cpp` (`CESL::algorithm`):
> Knuth-Morris-Pratt and Rabin-Karp substring search, std-style
> next/prev permutation and anagram test, UTF-8-aware longest common
> subsequence and common prefix/suffix, sliding-window longest unique run,
> line sorting (case-insensitive / descending / unique), byte rotation,
> Roman numerals, run-length encoding and a Boyer-Moore majority vote.
> 47 new assertions (1339 total).
>
> **7.3.0**：新增 `algorithm.h` / `algorithm.cpp`（`CESL::algorithm`）：
> KMP 与 Rabin-Karp 子串搜索、std 风格的下一个/上一个排列与变位词判断、
> UTF-8 感知的最长公共子序列与公共前缀/后缀、滑动窗口最长无重复段、
> 行排序（忽略大小写/降序/去重）、字节循环左移、罗马数字、游程编码与
> Boyer-Moore 多数投票。新增 47 项断言（共 1339 项）。
>
> **7.2.0** — promotes `7.2.0-snapshot` to the official release. The public
> API is unchanged from the snapshot: no new modules or behavior changes
> (1292 total assertions). `CPPSTRING_VERSION` is now the plain semver string
> `7.2.0` (version code `70200`).
>
> **7.2.0**：`7.2.0-snapshot` 转正为正式版。公开 API 与快照一致：未新增模块，
> 无行为变更（共 1292 项断言）。`CPPSTRING_VERSION` 现为正式 semver 串
> `7.2.0`（版本码 `70200`）。
>
> **7.2.0-snapshot** — marks the start of the 7.2.0 development line. No
> public API or source changes in this snapshot; `CPPSTRING_VERSION` becomes
> the semver prerelease string `7.2.0-snapshot` (version code `70200`). The
> CMake project version stays numeric `7.2.0` because CMake only accepts
> numeric components. The local test suite gained one prerelease-aware
> version assertion (1292 total).
>
> **7.2.0-snapshot**：标记 7.2.0 开发线的起点。本快照不含公开 API 或源码
> 变更；`CPPSTRING_VERSION` 变为 semver 预发布串 `7.2.0-snapshot`
> （版本码 `70200`）。CMake 工程版本保持数字 `7.2.0`（CMake 仅接受数字
> 版本段）。本地测试套件新增 1 项预发布感知的版本断言（共 1292 项）。
>
> **7.1.1** — moves the four `langcvt` public headers from `include/langcvt/`
> to `include/CESL/String/langcvt/`, so the standard include spelling is
> `<cppString/langcvt/pycvt.h>` (and likewise for `langcvt.h`, `Javacvt.h` and
> `jscvt.h`). No API or behavior changes; the test count stays at 1291.
>
> **7.1.1**：将四个 `langcvt` 公开头文件从 `include/langcvt/` 移到
> `include/CESL/String/langcvt/`，统一使用标准写法
> `<cppString/langcvt/pycvt.h>`（`langcvt.h`、`Javacvt.h`、`jscvt.h` 同理）。
> API 与行为不变，断言数仍为 1291 项。
>
> **7.1.0** — adds a new public header group `langcvt/` with `langcvt.h`,
> `pycvt.h`, `Javacvt.h` and `jscvt.h`. `CESL::pycvt`, `CESL::javacvt` and
> `CESL::jscvt` execute Python, Java and JavaScript source code, returning a
> `CESL::langcvt::Result` with exit code, stdout, stderr, `started` and
> `timed_out`. Source text is passed to `exec::invoke()` as an argv element —
> never through a shell — and Java uses the Java 11+ single-file source
> launcher. 12 new assertions (1291 total).
>
> **7.1.0**：新增公开头文件组 `langcvt/`，包含 `langcvt.h`、`pycvt.h`、
> `Javacvt.h` 与 `jscvt.h`。`CESL::pycvt`、`CESL::javacvt` 与
> `CESL::jscvt` 可执行 Python、Java 与 JavaScript 源码，返回包含退出码、
> 标准输出、标准错误、`started` 与 `timed_out` 的
> `CESL::langcvt::Result`。源码通过 `exec::invoke()` 作为 argv 参数传递，
> 不经过 shell；Java 使用 Java 11+ 单文件源码启动方式。新增 12 项断言（共 1291 项）。
>
> **7.0.0** — breaking API change: every public symbol now lives in `cppstr`;
> the former short namespace and any compatibility alias are gone. Headers,
> implementations, the test harness, examples and documentation were updated
> consistently. Migrate by using `CESL::cppString` and qualifying helpers as
> `CESL::*`. No files or assertions were added (1279 total).
>
> **7.0.0**：破坏性 API 变更：所有公开符号现统一位于 `cppstr`，旧短命名空间及
> 兼容别名均已移除。头文件、实现、测试、示例与文档全部同步更新。升级时使用
> `CESL::cppString`，辅助模块以 `CESL::*` 限定。未新增文件或断言（共 1279 项）。
>
> **6.1.0** — adds `csurl.h` / `csurl.cpp` (`CESL::csurl`), a small synchronous
> HTTP/HTTPS client for reading web pages and APIs. Windows uses the built-in
> WinHTTP API (HTTP + HTTPS); other platforms use a compact POSIX socket client
> over HTTP. There is no curl and no third-party dependency. URL parsing reuses
> `CESL::url`; `get()` returns a `Response` (status / body / content-type / final
> URL / error) and never throws on transport failure, while `fetch()` returns
> the body on 2xx or throws. Redirects, timeouts, a body cap and a custom
> user-agent are supported. 21 new assertions (1279 total).
>
> **6.1.0**：新增 `csurl.h` / `csurl.cpp`（`CESL::csurl`），用于读取网页与调用 API
> 的轻量同步 HTTP/HTTPS 客户端。Windows 使用系统内置 WinHTTP（HTTP + HTTPS），
> 其他平台使用精简的 POSIX socket 客户端（HTTP）。不依赖 curl 或任何第三方库。
> URL 解析复用 `CESL::url`；`get()` 返回 `Response`（状态码 / 正文 / Content-Type /
> 最终 URL / 错误），传输失败不抛异常；`fetch()` 在 2xx 时返回正文，否则抛异常。
> 支持重定向、超时、正文大小上限与自定义 User-Agent。新增 21 项断言（共 1279 项）。
>
> **6.0.0** — a major release introducing `macro.h`, a header-only macro
> layer built on the library version macros. It provides two-stage stringizing
> and token pasting (`STR` / `XSTR` / `CAT` / `XCAT` / `CAT3` / `XCAT3`), an
> integer `CPPSTRING_VERSION_CODE` with `AT_LEAST` / `LESS_THAN` / `EQ` gates,
> compiler / platform / build-mode detection, portable attributes (`NODISCARD`,
> `DEPRECATED`, `LIKELY` / `UNLIKELY`, `FALLTHROUGH`, `FORCEINLINE`, ...),
> source-location diagnostics (`FUNC` / `HERE` / `FILE_LINE` / `VARSTR`), and
> release-active assertion / helper macros. All macros are self-contained —
> there is no `macro.cpp` and no extra link dependency. 49 new assertions
> (1258 total).
>
> **6.0.0**：major 版本，新增纯头文件 `macro.h` 编译期宏工具层，与库版本宏打通。
> 提供两阶段字符串化与 token 连接（`STR` / `XSTR` / `CAT` / `XCAT` / `CAT3` /
> `XCAT3`）、整数版本码 `CPPSTRING_VERSION_CODE` 与 `AT_LEAST` / `LESS_THAN` /
> `EQ` 门控、编译器 / 平台 / 构建模式探测、可移植属性（`NODISCARD`、`DEPRECATED`、
> `LIKELY` / `UNLIKELY`、`FALLTHROUGH`、`FORCEINLINE` 等）、源码位置诊断
> （`FUNC` / `HERE` / `FILE_LINE` / `VARSTR`）以及在 release 构建仍生效的
> 断言与辅助宏。所有宏自包含，无 `macro.cpp`、无额外链接依赖。新增 49 项断言
> （共 1258 项）。
>
> **5.7.0** — adds `toml.h` / `toml.cpp` (`CESL::toml`), a TOML 1.0 core-subset
> reader and deterministic writer built on the existing `CESL::json::Value` tree.
> It handles comments, bare / quoted / dotted keys, `[table]` headers, basic /
> literal / multiline strings (including unicode escapes), decimal / hex /
> octal / binary integers, floats, `inf` / `nan`, booleans, arrays and inline
> tables. Date-time literals are kept as strings, array-of-tables is rejected,
> and integers beyond double precision are refused rather than silently rounded.
> 57 new assertions (1209 total).
>
> **5.7.0**：新增 `toml.h` / `toml.cpp`（`CESL::toml`），基于已有 `CESL::json::Value`
> 数据模型实现 TOML 1.0 核心子集的解析与确定性序列化。支持注释、裸键 /
> 引号键 / 点分键、`[table]` 表头、基本 / 字面 / 多行字符串（含 unicode 转义）、
> 十进制 / 十六进制 / 八进制 / 二进制整数、浮点数、`inf` / `nan`、布尔、
> 数组与内联表。日期时间字面量按字符串保留，`[[数组表]]` 明确拒绝，超出
> double 精确表示范围的整数直接拒绝而非静默丢精度。新增 57 项断言（共 1209 项）。
>
> **5.6.10** — fixes inherited from 5.6.9: `semver::bump_major` / `bump_minor` / `bump_patch` incremented a parsed `long long` component without a guard; a version at LLONG_MAX overflowed (undefined behaviour) and produced a smaller version instead of being rejected.
> 3 regression assertions were added (1152 total).
>
> **5.6.10**：修复 5.6.9 遗留缺陷：`semver::bump_major` / `bump_minor` / `bump_patch` 直接自增解析后的 `long long` 分量且无保护；分量取到 LLONG_MAX 时发生有符号溢出（未定义行为），还会产出更小的版本号而不是拒绝。 新增 3 项回归断言（共 1152 项）。
>
> **5.6.9** — fixes inherited from 5.6.8: `cppString::substr_between` threw a misleading "empty string" error for empty inputs and equal bounds, used the wrong exception type for real out-of-range bounds, and let an explicit count read past end_pos.
> 5 regression assertions were added (1149 total).
>
> **5.6.9**：修复 5.6.8 遗留缺陷：`cppString::substr_between` 对空串和相等区间抛出误导性的「空字符串」异常、对真正越界使用错误异常类型，且显式 count 会越过 end_pos 读取。 新增 5 项回归断言（共 1149 项）。
>
> **5.6.8** — fixes inherited from 5.6.7: `file::read_lines` stripped a trailing CR even from the final line of a file that has no newline, so a CR that is part of the data was silently lost on a write/read round trip.
> 1 regression assertions were added (1144 total).
>
> **5.6.8**：修复 5.6.7 遗留缺陷：`file::read_lines` 会剥离文件末行（无换行符）结尾的 CR，导致数据中本应保留的 CR 在写入/读取往返时丢失。 新增 1 项回归断言（共 1144 项）。
>
> **5.6.7** — fixes inherited from 5.6.6: `startsWith` / `endsWith` threw `Invalid_Argument` when the prefix or suffix was longer than the string (and on empty strings for the char overloads), the opposite of standard string semantics and a common crash source in callers.
> 8 regression assertions were added (1143 total).
>
> **5.6.7**：修复 5.6.6 遗留缺陷：`startsWith` / `endsWith` 在前缀或后缀长于原串时抛 `Invalid_Argument`（char 重载对空串也抛异常），与标准字符串语义相反，调用方极易误触发。 新增 8 项回归断言（共 1143 项）。
>
> **5.6.6** — fixes inherited from 5.6.5: `cppString::at` / `substr` leaked `std::out_of_range` from the underlying string while every other range-checked API in the library throws `CESL::Index_Out_Of_Range`.
> 3 regression assertions were added (1135 total).
>
> **5.6.6**：修复 5.6.5 遗留缺陷：`cppString::at` / `substr` 把底层字符串的 `std::out_of_range` 直接抛给调用方，而库内其它越界接口统一抛 `CESL::Index_Out_Of_Range`。 新增 3 项回归断言（共 1135 项）。
>
> **5.6.5** — fixes inherited from 5.6.4: `utf8::sub(s, start, len)` tested `start + len > count`; an enormous length wrapped the addition, bypassed the bounds check and produced a wrong substring instead of the documented `Index_Out_Of_Range`.
> 3 regression assertions were added (1132 total).
>
> **5.6.5**：修复 5.6.4 遗留缺陷：`utf8::sub(s, start, len)` 用 `start + len > count` 判断，超大长度使加法回绕，绕过越界检查并返回错误子串，而不是文档承诺的 `Index_Out_Of_Range`。 新增 3 项回归断言（共 1132 项）。
>
> **5.6.4** — fixes inherited from 5.6.3: `csv::from_json(v, false)` always promoted the first JSON array to a header, so a headerless document lost its first data row and `to_json`/`from_json` were not inverse as documented.
> 3 regression assertions were added (1129 total).
>
> **5.6.4**：修复 5.6.3 遗留缺陷：`csv::from_json(v, false)` 总把第一个 JSON 数组当作表头，导致无表头文档丢失首行数据，`to_json`/`from_json` 不符合文档承诺的互逆关系。 新增 3 项回归断言（共 1129 项）。
>
> **5.6.3** — fixes inherited from 5.6.2: `csv::parse` silently appended characters that follow a closing quote to the field (`"a"x` became `ax`), which violates RFC 4180 and hides malformed input.
> 2 regression assertions were added (1126 total).
>
> **5.6.3**：修复 5.6.2 遗留缺陷：`csv::parse` 把闭合引号之后的字符静默拼进字段（如 `"a"x` 变成 `ax`），违反 RFC 4180 且掩盖了非法输入。 新增 2 项回归断言（共 1126 项）。
>
> **5.6.2** — fixes inherited from 5.6.1: `coding::fromBinary` / `fromOctal` rejected empty input even though their documented contract (length must be a multiple of 8 / 3) allows it, breaking `toBinary`/`toOctal` round trips for empty data.
> 4 regression assertions were added (1124 total).
>
> **5.6.2**：修复 5.6.1 遗留缺陷：`coding::fromBinary` / `fromOctal` 拒绝空输入，而其文档契约只要求长度为 8 / 3 的倍数，导致空数据的 `toBinary`/`toOctal` 往返失败。 新增 4 项回归断言（共 1124 项）。
>
> **5.6.1** — bug-fix release, no new modules and no new API:
> `json::parse` now keeps one entry per object key (last duplicate wins)
> instead of emitting duplicate keys; JSON Pointer rejects malformed `~`
> escapes (`~2`, trailing `~`) as RFC 6901 requires;
> `url::set_query_param` collapses a repeated key instead of leaving
> several identical pairs; `validate::is_ipv4_cidr` rejects leading-zero
> masks such as `/01` and `/00`; and the `csv::parse` header comment was
> corrected to state that CRLF inside quoted fields is preserved.
> 17 regression assertions were added (1120 total).
>
> **5.6.1**：缺陷修复版本，不新增模块、不新增接口。`json::parse` 现在对每个
> 对象键只保留一项（重复键取最后一个），不再输出重复键；JSON Pointer 按
> RFC 6901 拒绝非法 `~` 转义（`~2`、结尾孤立 `~`）；`url::set_query_param`
> 会合并重复键，不再留下多条相同的 `key=value`；`validate::is_ipv4_cidr`
> 拒绝 `/01`、`/00` 这类带前导零的掩码；同时修正 `csv::parse` 头文件注释，
> 明确引号字段内的 CRLF 是原样保留的。新增 17 项回归断言（共 1120 项）。
>
> **5.6.0** — the published tree is split into `include/CESL/String/*.h`
> (headers only — the only thing users include) and `src/*.cpp`
> (implementations, never installed). `CESL::exec` gains `execute(command)` /
> `execute(Actuator, command)`, returning a bool, and `getExecResult(command)` /
> `getExecResult(Actuator, command)`, returning the merged execution transcript.
> The default actuator is cmd.exe on Windows (/bin/sh on POSIX). C++ forbids a
> defaulted parameter in front of a non-defaulted one, so two overloads keep the
> actuator-first calling style. 14 new assertions (1103 total).
>
> **5.6.0**：发布目录拆分为 `include/CESL/String/*.h`（只放头文件，用户只需包含它）
> 与 `src/*.cpp`（实现文件，不安装）。`CESL::exec` 新增 `execute(command)` /
> `execute(Actuator, command)` 返回 bool，以及 `getExecResult(command)` /
> `getExecResult(Actuator, command)` 返回合并后的执行过程输出。默认执行器在
> Windows 为 cmd.exe（POSIX 为 /bin/sh）；因 C++ 不允许默认参数位于非默认参数
> 之前，改用两个重载保留「执行器在前」的调用方式。新增 14 项断言（共 1103 项）。
>
> **5.5.0** — adds `exec.h` / `exec.cpp` (`CESL::exec`): execute external
> commands and capture raw stdout, stderr and the exit code. `run` / `cmd` /
> `powershell` go through a shell, `invoke(argv)` starts a program directly.
> `Options` covers shell choice, working directory, timeout (on Windows a job
> object kills the whole child process tree) and stderr merging; helpers are
> `capture`, `exists`, `quote` and `build_command`. No third-party dependency,
> 21 new assertions (1089 total).
>
> **5.5.0**：新增 `exec.h` / `exec.cpp`（`CESL::exec`），用于执行 cmd / PowerShell /
> shell 命令并捕获原始 stdout、stderr 与退出码。`run` / `cmd` / `powershell` 经
> shell 执行，`invoke(argv)` 不经 shell 直接启动程序；`Options` 支持选择 shell、
> 工作目录、超时（Windows 用 Job Object 终止整棵进程树）与 stderr 合并，
> 另有 `capture` / `exists` / `quote` / `build_command`。无第三方依赖，
> 新增 21 项断言（共 1089 项）。
>
> **5.4.2** — bug-fix release: no new modules and no new API. `json::dump()`
> now rejects NaN/Infinity instead of emitting non-JSON `nan` / `inf`; a URI
> keeps a present-but-empty authority (`file:///tmp/a`, `http:///p`);
> `csv::parse` preserves CRLF inside quoted fields and round-trips a blank
> line as a record with zero fields; `datetime::duration` and
> `datetime::relative` no longer overflow on `INT64_MIN`. 23 regression
> assertions were added (1068 total).
>
> **5.4.2**：缺陷修复版本，不新增模块、不新增接口。修复 JSON 把 NaN/Infinity
> 序列化成非法 `nan` / `inf`、URL 空 authority 丢失 `//`、CSV 引号字段内
> CRLF 被折叠成 LF、空行往返不一致，以及 `datetime::duration` /
> `relative` 在 `INT64_MIN` 下的有符号溢出。新增 23 项回归断言（共 1068 项）。
>
> **5.4.1** — all library sources now live in `include/CESL/String/`; CMake
> install/export rules and a sample vcpkg portfile were added; the export macro
> no longer hardcodes `__declspec` (so non-MSVC toolchains work), include guards
> use project-owned identifiers and every file carries an SPDX header. The
> calendar conversion in `datetime.cpp` was rewritten independently.
> New helpers, **no new modules**: `utf8::has_bom / strip_bom / add_bom`,
> `ljust / rjust / repeat`, `validate::is_slug / is_ipv4_cidr`.
> Source provenance: [ORIGINALITY.md](ORIGINALITY.md).
>
> **5.4.1**：库源码统一移入 `include/CESL/String/`；新增 CMake 安装/导出与 vcpkg
> 端口示例；修正跨平台导出宏、include guard 与 SPDX 版权头；日期换算算法独立重写。
> 新增函数（不新增模块）：UTF-8 BOM 处理、左右对齐与重复、slug / IPv4 CIDR 校验。
> 源码来源说明见 `ORIGINALITY.md`。

## Features

### Core class — `CESL::cppString` (`cppString.h`)

- Full `std::string` parity interface: `append` / `insert` / `erase` / `assign` /
  `resize` / `compare` / `rfind` / `find_first_of` / `find_first_not_of` / `substr` …
- Iterators (works with `std::ranges`), `operator<=>`, stream `<<` / `>>`,
  `std::hash` specialization, `std::formatter` support
- Rich extras: `split`, `join`, `trim`, `replace`, `toUpper` / `toLower`,
  `startsWith` / `endsWith` / `contains`, `format`, `concat`, `toNumber` / `fromNumber`,
  repetition (`operator*`), regex helpers
- Typed exception hierarchy (`String_Error`, `Invalid_Argument`,
  `Index_Out_Of_Range`, `Empty_String`, `Invalid_Conversion`, `Invalid_Operation`)

### `utf8.h` — `CESL::utf8`

Strict validation (rejects truncation, overlongs, surrogates, > U+10FFFF),
codepoint-length, char-indexed substring, per-character split, codepoint
encode/decode, char-aware reverse, terminal `display_width` (CJK = 2 columns),
plus `truncate_by_width` / `pad_by_width` that never split a character.

### `coding.h` — `CESL::coding`

Base64 / Base32 / Base58 (Bitcoin alphabet) / Base64URL (RFC 4648), hex,
binary, octal, URL percent-encoding, integer radix 2–36, ROT13 / Caesar
cipher, Morse code.

### `json.h` — `CESL::json`

Full JSON (RFC 8259): a `Value` variant type (null / bool / number / string /
array / object, insertion-ordered objects), a strict recursive-descent
`parse` with byte-position error messages, and `dump` in compact or
pretty-printed form. Round-trip safe: `parse(x.dump()) == x`.
Also RFC 6901 JSON Pointer (`pointer` / `set_pointer`), RFC 7386 JSON
Merge Patch (`merge`) and RFC 6902 JSON Patch (`patch`, all six operations).

### `csv.h` — `CESL::csv`

Full RFC 4180 documents: `Document` with an optional header row, named
column access, `parse` (quoted separators, doubled quotes, embedded
newlines, CRLF preserved verbatim inside quoted fields), delimiter
auto-detection, and `write` with configurable quoting and line endings. Extends the single-line
`csv::escape` / `csv::split` helpers in `method.h`. `to_json` / `from_json`
convert between documents and JSON object/array forms (lossless round trip).

### `ini.h` — `CESL::ini`

INI / configuration files: ordered sections and keys, `;` / `#` comments
(including inline), quoted values with escapes, typed getters
(`get_int` / `get_double` / `get_bool`), `set` / `erase` / `erase_section`,
and a `dump` serializer. The unnamed global section uses `*_global` helpers.

### `csurl.h` — `CESL::csurl`

Small synchronous web reader with no curl and no third-party dependency.
`get(url, options)` returns a `Response` with `status`, `body`, `content_type`,
`final_url` and `error`; transport problems produce `status == 0` and a
non-empty `error()` rather than an exception. `fetch(url, options)` returns
the body for 2xx responses and throws `Invalid_Operation` otherwise. URLs are
parsed with `CESL::url`; only http/https are accepted, malformed URLs or options
throw `Invalid_Argument`. Redirects, per-operation timeout, a body byte cap
and a custom user-agent are configurable via `Options`. Windows uses the
system WinHTTP API (HTTP + HTTPS, https detected by `supports_https()`);
POSIX builds use a small HTTP/1.0 socket client and reject https explicitly.

### `macro.h` — compile-time macro layer (header-only)

Built on the version macros in `cppString.h`. Two-stage stringizing
(`CPPSTRING_STR` / `CPPSTRING_XSTR`) and token pasting (`CPPSTRING_CAT` /
`CPPSTRING_XCAT` plus three-token `CAT3` / `XCAT3`); `CPPSTRING_VERSION_CODE`
and `CPPSTRING_VERSION_AT_LEAST` / `LESS_THAN` / `EQ` for `#if` and
`static_assert`; compiler / platform / build-mode flags; portable attributes
(`CPPSTRING_NODISCARD`, `CPPSTRING_DEPRECATED`, `CPPSTRING_LIKELY` /
`CPPSTRING_UNLIKELY`, `CPPSTRING_FALLTHROUGH`, `CPPSTRING_FORCEINLINE`,
`CPPSTRING_NOINLINE`, `CPPSTRING_UNUSED`); source location (`CPPSTRING_FUNC`,
`CPPSTRING_FILE_LINE`, `CPPSTRING_HERE`, `CPPSTRING_VARSTR`); and helpers
(`CPPSTRING_COUNT_OF`, `CPPSTRING_STATIC_ASSERT`, `CPPSTRING_ASSERT_ALWAYS`,
`CPPSTRING_LIT`). No `macro.cpp` exists — include the header and go.

### `toml.h` — `CESL::toml`

TOML 1.0 core subset on top of `CESL::json::Value`: `parse` reads comments,
bare / quoted / dotted keys, `[table]` headers, basic / literal / multiline
strings, decimal / hex / octal / binary integers, floats, booleans, arrays
and inline tables; `dump` emits a deterministic document that preserves key
insertion order across a round trip. Malformed input throws `Invalid_Format`
with line and byte position, out-of-range numbers throw `Invalid_Conversion`.
Date-time literals are preserved as strings and array-of-tables is rejected.

### `url.h` — `CESL::url`

RFC 3986 URI handling: `Url` parses and rebuilds scheme / userinfo / host /
port / path / query / fragment (including IPv6 authorities), exposes decoded
query parameters, and resolves relative references with `resolve()`
(dot-segment removal included). `encode` / `decode` wrap percent-encoding.

### `unicode.h` — `CESL::unicode`

Code-point level internationalization: `fold_case` (ASCII, Latin-1,
Latin Extended-A, Greek, Cyrillic), `to_fullwidth` / `to_halfwidth`,
`transliterate` (Latin diacritics, ligatures, Greek and Cyrillic → ASCII),
and `decompose` / `compose` (NFD-like / NFC-like for precomposed Latin).
Curated tables, not a full UCD implementation.

### `fmt.h` — `CESL::fmt`

Type-safe `format("{} / {1} / {{escaped}}", ...)` with positional and indexed
arguments, alignment / fill / zero-padding, integer bases (`d`, `x`, `X`, `b`,
`o` with `#` prefixes), float precision (`f`, `e`, `g`), signs, and string
precision (UTF-8 aware). Bad syntax or a mismatched spec throws a typed
exception. Argument conversion is header-only; parsing lives in the library.

### `ansi.h` — `CESL::ansi`

Terminal escape-sequence helpers: `strip`, `has_ansi`, `visible_width`
(CJK-aware), width-based `truncate` / `pad` that preserve SGR codes, and
`style` / `fg` / `rgb` / `bold` / `underline` / `inverse` / `reset` builders.

### `binary.h` — `CESL::binary`

Raw byte parsing built around `CESL::String` buffers (embedded NUL bytes are
safe). `to_hex` / `from_hex` (with `0x`, `:` and whitespace tolerant input),
`to_bits` / `from_bits`, a classic `hex_dump` with ASCII sidebar, `printable`,
bit-level helpers (`get_bit` / `set_bit` / `popcount` / `reverse_bits`,
`bit_and` / `bit_or` / `bit_xor` / `bit_not`, byte swaps), pattern scanning
(`find` / `find_all` / `split` / `slice`) and binary-mode `load_file` /
`save_file`. `Reader` is a cursor parser for u8/i8 → u64/i64, f32/f64 in
either byte order (per-call override supported), `peek` / `bytes` / `rest`,
`cstring` / `line` / `read_until`, LEB128 `varint` and zig-zag `svarint`,
`match` / `skip_to` signatures, `seek` / `skip` / `align` with bounds checks.
`Writer` is its chainable counterpart, and `pack<T>()` wraps single values.
Out-of-bounds reads throw `Index_Out_Of_Range`, malformed data throws
`Invalid_Conversion`.

原始字节解析，缓冲区用 `CESL::String`（可含 `\0`）：hex / bit 文本互转、
`hex_dump`、可见化、位运算与字节序交换、模式查找与切片、二进制文件读写。
`Reader` 提供大小端整数 / 浮点、varint / svarint、C 字符串、行读取、
签名匹配、对齐与越界检查；`Writer` 可链式写回，`pack<T>()` 打包单个值。
越界抛 `Index_Out_Of_Range`，格式错误抛 `Invalid_Conversion`。

### `file.h` — `CESL::file`

Full file-system layer on top of `std::filesystem` (UTF-8 paths survive the
round trip). Queries: `exists` / `is_regular_file` / `is_directory` /
`is_empty` / `equivalent` / `equals`, metadata (`size`, `last_modified` in
Unix seconds, `size_string`, `filename` / `stem` / `extension`), path
resolution (`absolute` / `canonical` / `weakly_canonical` / `relative`,
`current_path`, `temp_directory`, `home_directory`). Lifecycle:
`create_directory(s)`, `remove` / `remove_all`, `copy` / `move` with overwrite,
`touch`, `truncate`. Content: `read_text` / `write_text` / `append_text`,
`read_lines` / `write_lines` (CRLF aware), `read_bytes` / `write_bytes`,
`read_chunk`, `for_each_line`, `write_text_atomic`. Directory `list` returns
sorted `Entry` records (optional recursive) and `find` filters by extension.
`hash()` integrates the checksum module (md5 / sha256 / crc32 / adler32 /
fnv1a64). Queries never throw; filesystem failures are reported as
`Invalid_Operation` (or `false` from lifecycle helpers).

基于 `std::filesystem` 的完整文件操作层（UTF-8 路径无损）：存在性 / 类型判断、
大小与修改时间、文件名 / 扩展名、绝对路径 / 规范化 / 相对路径 / 工作目录、
创建删除复制移动、`touch` / `truncate`、文本与字节读写、逐行读写（兼容 CRLF）、
分块读取、逐行回调、临时文件 + rename 的原子写、目录遍历与按扩展名查找，
以及复用 checksum 模块的文件哈希。查询函数不抛异常；文件系统错误统一为
`Invalid_Operation`（生命周期类函数返回 `false`）。

### `regex.h` — `CESL::regex`

`CESL`-friendly ECMAScript regular expressions (POSIX ERE grammar is
available via `Option::extended`). `escape` quotes metacharacters;
`is_match` / `search` / `match` / `find_all` / `count` cover matching, with
`Match` exposing the whole match, byte offset, length and numbered capture
groups. `replace` / `replace_all` expand `$0..$9`, `${n}`, `$&`, `$$` and
`\1`-style references, plus a callback overload; `split` preserves trailing
empty fields. `Option::icase` enables case-insensitive matching. Use the fully
qualified `CESL::regex::` prefix if you also have `using namespace std;`.
Invalid patterns throw `Invalid_Argument`, a bad group reference throws
`Invalid_Format`, and a bad group index throws `Index_Out_Of_Range`.

面向 `CESL` 的 ECMAScript 正则封装（也可用 `Option::extended` 切换 POSIX
ERE 语法）：`escape` 转义元字符；`is_match` / `search` / `match` / `find_all` /
`count` 做匹配，`Match` 提供完整匹配、字节偏移、长度与编号捕获组；`replace` /
`replace_all` 支持 `$1`、`${1}`、`$&`、`$$`、`\1` 反向引用及回调重载；
`split` 保留尾部空字段；`Option::icase` 忽略大小写。无效正则抛
`Invalid_Argument`，无效组引用抛 `Invalid_Format`，组下标越界抛
`Index_Out_Of_Range`。与 `std::regex` 同名，建议始终写 `CESL::regex::` 全限定。

### `datetime.h` — `CESL::datetime`

Timezone-aware date/time on the proleptic Gregorian calendar, with no
time-zone database dependency. `DateTime` carries date, time, milliseconds
and a UTC offset; `parse` accepts ISO 8601 / RFC 3339 (date only, `T` or
space separator, fractional seconds, `Z` / `±HH:MM` / `±HHMM` / `±HH`)
and returns `std::nullopt` on bad input. `format` implements a strftime-like
subset (`%Y %y %m %d %H %I %M %S %p %f %j %a %A %b %B %z %%`), with
`to_iso8601` / `to_rfc3339` shortcuts. `to_unix` / `from_unix` round-trip
epoch seconds (including pre-1970 dates), and `days_from_civil` /
`civil_from_days`, `is_leap_year`, `days_in_month`, `weekday`,
`day_of_year`, `add_days` / `add_seconds`, `diff_seconds` / `diff_days` cover
calendar arithmetic. `utc_now` / `local_now` / `unix_now` read the clock;
`relative` and `duration` produce human-readable strings. Invalid dates
throw `Invalid_Conversion`, out-of-range offsets `Invalid_Argument`.

时区感知的日期时间模块，基于通用格里高利历算法、不依赖时区数据库：
`DateTime` 含年月日时分秒、毫秒与 UTC 偏移；`parse` 解析 ISO 8601 / RFC 3339
（纯日期、`T` 或空格分隔、小数秒、`Z` / `±HH:MM` / `±HHMM` / `±HH`），
非法输入返回 `std::nullopt`；`format` 支持类 strftime 占位符，
`to_iso8601` / `to_rfc3339` 为快捷方式；`to_unix` / `from_unix` 与
Unix 时间戳互转（支持 1970 年以前），另有闰年、月天数、星期、年内天数、
日期加减与差值、`utc_now` / `local_now` / `unix_now`、相对时间与时长格式化。
无效日期抛 `Invalid_Conversion`，越界时区偏移抛 `Invalid_Argument`。

### `exec.h` — `CESL::exec`

Run external commands and capture raw stdout / stderr plus the exit code.
`run` / `cmd` / `powershell` go through a shell (cmd.exe, PowerShell via
`-EncodedCommand`, or sh / bash / pwsh on POSIX); `invoke(argv)` starts an
executable directly without any shell. `Options` selects the shell, working
directory, a timeout (0 = wait forever) and stderr merging; `Result` exposes
`out` / `err` / `exit_code` / `started` / `timed_out` / `ok()` / `output()`.
Helpers: `capture` (stdout only, throws on start failure or timeout),
`exists` (PATH lookup), `quote` (platform shell quoting) and `build_command`
(the exact command line, for logging). Windows uses `CreateProcessW` with
anonymous pipes and a job object so a timeout kills the whole child tree;
POSIX uses `fork` / `execvp` with `poll`. No third-party dependency.

Short-form API: `execute(command)` is a bool shortcut — true only when the
process started, did not time out and exited 0; `getExecResult(command)`
returns the full transcript with stderr merged into stdout. Both also have an
actuator-first overload, `execute(Actuator, command)` and
`getExecResult(Actuator, command)`. The default actuator is cmd.exe on Windows
and /bin/sh on POSIX; explicit values are `cmd.exe`, `powershell.exe`, `pwsh`,
`sh`, `bash` or `auto` (a path and `.exe` suffix are accepted). An unknown
actuator throws `Invalid_Argument`. C++ does not allow a default argument
before a non-defaulted one, so the default is provided by the one-argument
overload rather than by `execute(Actuator = "cmd.exe", command)`.

**Security**: never concatenate untrusted input into a shell command — use
`invoke()` with an argv vector. Captured text is raw bytes: Windows console
programs usually emit the system OEM code page, not UTF-8.

执行外部命令并捕获原始 stdout / stderr 与退出码。`run` / `cmd` /
`powershell` 经 shell 执行（Windows cmd.exe、PowerShell 用 `-EncodedCommand`；
POSIX 用 sh / bash / pwsh），`invoke(argv)` 不经过 shell 直接启动程序。
`Options` 可指定 shell、工作目录、超时（0 表示不限时）与 stderr 合并；
`Result` 提供 `out` / `err` / `exit_code` / `started` / `timed_out` /
`ok()` / `output()`。另有 `capture`（只取 stdout）、`exists`（PATH 查找）、
`quote`（按平台转义参数）、`build_command`（返回实际命令行便于记录日志）。
Windows 用 `CreateProcessW` + 匿名管道 + Job Object（超时可终止整棵进程树），
POSIX 用 `fork` / `execvp` + `poll`，无第三方依赖。

简洁接口：`execute(command)` 返回 bool（进程成功启动、未超时且退出码为 0 才为
true）；`getExecResult(command)` 返回合并了 stderr 的完整执行过程输出。两者另有
「执行器在前」的重载 `execute(Actuator, command)` 与
`getExecResult(Actuator, command)`。默认执行器在 Windows 为 cmd.exe、POSIX 为
/bin/sh；显式可选 `cmd.exe`、`powershell.exe`、`pwsh`、`sh`、`bash`、`auto`
（允许带路径与 `.exe` 后缀），未知执行器抛 `Invalid_Argument`。C++ 不允许默认
参数出现在非默认参数之前，因此用单参数重载提供默认值，而不是
`execute(Actuator = "cmd.exe", command)`。

**安全提示**：不要把不可信输入拼进 shell 命令，应改用 `invoke()` 传 argv。
捕获内容是原始字节：Windows 控制台程序通常输出系统 OEM 代码页而非 UTF-8。

### `cppString/langcvt/` — `CESL::pycvt` / `CESL::javacvt` / `CESL::jscvt` and friends

Public headers: `<cppString/langcvt/langcvt.h>`, `<cppString/langcvt/pycvt.h>`,
`<cppString/langcvt/Javacvt.h>`, `<cppString/langcvt/jscvt.h>`,
`<cppString/langcvt/ccvt.h>`, `<cppString/langcvt/cppcvt.h>`,
`<cppString/langcvt/rustcvt.h>` and `<cppString/langcvt/c#cvt.h>`. They live under
the same `cppString/` include root as every other header, so adding only
`<prefix>/include` to the include path is enough. All adapters return
`CESL::langcvt::Result`, an alias of `CESL::exec::Result`, so callers get
`exit_code`, `out`, `err`, `started`, `timed_out`, `ok()` and `output()`.
`eval()` is the throw-on-failure variant that returns stdout only.

- `pycvt`: `run(code, Options)` executes `<interpreter> -c <code>` with optional
  trailing arguments. `default_interpreter()` picks `python3` or `python`.
- `jscvt`: `run(code, Options)` executes `node -e <code>` (or `nodejs`).
- `javacvt`: writes the source to a unique temporary `.java` file and invokes
  the Java 11+ single-file source launcher (`java File.java`). The class name
  is detected from the `class` declaration or supplied via `Options::class_name`;
  the temporary directory is removed before returning.
- `ccvt` / `cppcvt`: compile the source (`.c` / `.cpp`) with the first available
  driver — cc / gcc / clang / cl and c++ / g++ / clang++ / cl respectively,
  MSVC drivers addressed with `/Fe`, GNU-style drivers with `-o` — and run the
  produced executable.
- `rustcvt`: compiles `.rs` with `rustc -o` and runs the binary.
- `csharpcvt` (header `c#cvt.h`): compiles `.cs` with `csc` (the well-known
  .NET Framework install paths are probed on Windows) or `mcs`, then runs the
  assembly; set `Options::runner` (e.g. `mono`) on platforms where the
  assembly is not a native executable.
- For all compiled adapters a failing compilation is reported through the
  returned `Result` (`ok()` is false, diagnostics in `out` / `err`) and the
  binary is never started. The shared pipeline lives in `langcvt`:
  `temp_workspace` (unique temporary directory with RAII cleanup),
  `is_msvc_driver` and `compile_and_run`.

Source text is always passed as an argv element through `exec::invoke()`, never
interpolated into a shell command, so quotes and newlines survive unchanged.
A missing interpreter is reported through `Result`, not by throwing.

```cpp
#include <CESL/String/langcvt/pycvt.h>

cppstr::pycvt::Options options;
options.timeout = std::chrono::seconds{ 5 };
const auto result = cppstr::pycvt::run("print(6 * 7)", options);
if (result.ok())
    std::cout << result.out;
```

公开头文件为 `<cppString/langcvt/langcvt.h>`、`<cppString/langcvt/pycvt.h>`、`<cppString/langcvt/Javacvt.h>`、
`<cppString/langcvt/jscvt.h>`、`<cppString/langcvt/ccvt.h>`、`<cppString/langcvt/cppcvt.h>`、
`<cppString/langcvt/rustcvt.h>` 与 `<cppString/langcvt/c#cvt.h>`。适配器统一返回 `CESL::langcvt::Result`（即
`CESL::exec::Result` 的别名），可读取退出码、stdout、stderr、`started`、
`timed_out`，并调用 `ok()` / `output()`；`eval()` 只返回 stdout，失败时抛异常。

- `pycvt`：执行 `<interpreter> -c <code>`，可附加参数；自动选择 `python3` / `python`。
- `jscvt`：执行 `node -e <code>`（或 `nodejs`）。
- `javacvt`：把源码写入唯一临时 `.java` 文件，调用 Java 11+ 单文件源码启动器
  （`java File.java`）；类名自动识别，也可用 `Options::class_name` 指定；返回前删除临时目录。
- `ccvt` / `cppcvt`：把源码（`.c` / `.cpp`）交给首个可用的驱动编译——分别为
  cc / gcc / clang / cl 与 c++ / g++ / clang++ / cl，MSVC 系用 `/Fe`、GNU 系用
  `-o` 指定产物——然后运行生成的可执行文件。
- `rustcvt`：用 `rustc -o` 编译 `.rs` 并运行产物。
- `csharpcvt`（头文件 `c#cvt.h`）：用 `csc`（Windows 上额外探测 .NET Framework
  安装路径）或 `mcs` 编译 `.cs` 并运行程序集；程序集不是原生可执行文件的平台请
  设置 `Options::runner`（如 `mono`）。
- 编译型适配器编译失败时通过返回的 `Result` 报告（`ok()` 为 false，诊断在
  `out` / `err` 中），不会启动产物。共享管线位于 `langcvt`：`temp_workspace`
  （唯一临时目录 + RAII 清理）、`is_msvc_driver` 与 `compile_and_run`。

源码始终作为 argv 参数经 `exec::invoke()` 传递，不拼接进 shell 命令，引号与换行
不会被破坏。解释器缺失通过 `Result` 报告，不抛异常。

### `table.h` — `CESL::table`

ASCII table rendering with per-column alignment. Column widths use
`utf8::display_width`, so CJK text stays aligned in a terminal.

### `argparse.h` — `CESL::ArgParser`

Small command-line parser: `--long` / `-s` options, `--key=value`, combined
short flags (`-abc`), `--` terminator, positionals and an auto-generated
`help()` text.

### `method.h` — `CESL::`

Everyday text tools: `join`, `split_lines`, `split_by_any`, `pad_left/right`,
`center`, `capitalize`, `title_case`, `swap_case`, `snake/kebab/camel/pascal
case`, `wildcard_match`, `truncate`, `slug`, `chunk`, `ngrams`, `is_palindrome`,
`soundex`, `levenshtein`, `hamming`, `similarity`, `dice_coefficient`,
`is_anagram`, `common_prefix/suffix`, `word_count`, `wrap`, `indent`, `dedent`,
`squeeze`, `count`, `expand_tabs`, `reverse_words`, `diff_lines` (LCS) and
`unified_diff` (standard patch text),
`thousands_sep`, `human_size`, `human_duration`, `to_roman` / `from_roman`,
`render` (`{{key}}` templates), `generate_random`, `uuid_v4`, `to_bool`,
case-insensitive `icontains` / `istarts_with` / `iends_with`,
`json::escape/unescape`, `csv::escape/split`, `html::escape/unescape`,
plus simple file I/O (`read_file` / `read_lines` / `write_file`).

### `path.h` — `CESL::path`

Pure-string path handling (no filesystem access, normalized to `/`):
`join`, `normalize` (drive letters, UNC, `.`, `..`), `filename`, `stem`,
`extension`, `parent`, `is_absolute`, `relative`.

### `checksum.h` — `CESL::checksum`

CRC-32 (compile-time table), FNV-1a 64, Adler-32, MD5 (legacy, cache keys
only), SHA-256 and HMAC-SHA-256 — raw bytes and hex forms.

### `validate.h` — `CESL::validate`

`is_ipv4`, `is_ipv6` (with `::` compression and embedded IPv4 tails),
`is_email`, `is_uuid`, `is_url`, `is_mac_address`, `is_hex_color`,
`is_luhn`, `is_ascii`, `is_strong_password`, `is_iban` (mod-97),
`is_jwt`, `is_base64`, `is_hostname`, `is_json`, `is_date` (calendar-valid).

### `semver.h` — `CESL::semver`

Strict semver 2.0.0 validation and precedence comparison
(numeric identifiers, prerelease rules, build metadata ignored),
plus `bump_major` / `bump_minor` / `bump_patch`.

### `algorithm.h` — `CESL::algorithm`

Classic string & sequence algorithms (byte-level unless noted; nothing here
duplicates `method.h`):

- Search: `kmp_find`, `kmp_find_all(overlapping)` (Knuth-Morris-Pratt) and
  `rabin_karp_find` (rolling hash; every hit is verified byte by byte).
- Permutations: `next_permutation` / `prev_permutation` (std-style, wrap
  around) and the anagram test `is_permutation_of`.
- Common sequences (UTF-8 aware per code point): `longest_common_subsequence`,
  `longest_common_prefix`, `longest_common_suffix`.
- Sliding window: `longest_unique_run` — longest run of non-repeating bytes.
- Lines: `sort_lines` with `{ case_insensitive, descending, unique }` options
  and byte `rotate`.
- Reductions: `to_roman` / `from_roman` (1..3999), `run_length_encode` /
  `run_length_decode`, and the Boyer-Moore `majority_byte` vote.

```cpp
#include <CESL/String/algorithm.h>

const auto hits = cppstr::algorithm::kmp_find_all("aabaab", "aab");
// hits == { 0, 3 }
```

### `strcct.h` — `CESL::strcct`

Compile-time concepts and traits describing string-like types, plus small
generic helpers constrained by them (header-heavy; the `.cpp` only holds the
shared slow paths):

- Concepts: `char_type`, `byte_char_type`, `byte_range`, `string_like`
  (containers, views and arrays of narrow bytes), `string_object_like`
  (also provides `size()` / `data()`), `string_view_like` (trivially
  copyable), `appendable`, `stream_outputable`, `stream_inputable` and
  `to_string_convertible`.
- Traits: `is_string_like_v`, `is_string_object_like_v`,
  `is_string_view_like_v`, `is_byte_range_v`, `is_appendable_v`,
  `is_stream_outputable_v`, `is_stream_inputable_v`,
  `is_to_string_convertible_v`, the 12 new `is_*_v` counterparts and `char_t`.
- Finer concepts (7.5.1): `wide_char_type` / `unicode_unit_type` /
  `plain_char_type` for character classification, `indexable_string`,
  `resizable_string`, `clearable_string`, `substring_provider`,
  `findable_string`, `plus_assignable` for container protocols, and
  `owning_string`, `c_string_like`, `string_constructible_from<S, T>` for
  ownership / conversion semantics.
- Helpers: `concat(parts...)`, `join(sep, parts...)`, `to_view(s)`,
  `byte_size(s)` and `is_empty(s)` — all accept any `string_like` argument
  (`std::string`, `std::string_view`, `CESL`, `std::vector<char>`,
  `std::array<char, N>`, string literals); wide characters are outside the
  byte-oriented domain.

```cpp
#include <CESL/String/strcct.h>

CESL::String s = cppstr::strcct::join(", ", "a", std::string{"b"},
    CESL::String{"c"});
// s == "a, b, c"
```

### `excel.h` — `CESL::excel`

Dependency-free Excel `.xlsx` support (OOXML core subset):

- `Cell` / `Sheet` / `Workbook`: sparse cell storage, typed cells
  (`Empty`, `String`, `Number`, `Boolean`, `Formula`), named sheets,
  `load` / `save` and binary-safe `parse` / `dump`.
- A1 references: `column_name` (0 -> "A"), `column_index`, `parse_ref`
  (`"$B$12"` -> row 11, column 1), `format_ref`.
- Reading: ZIP stored + DEFLATE entries, shared strings (including rich-text
  runs), inline strings, numbers, booleans, formulas with cached values.
- Writing: minimal OOXML parts, inline strings, stored ZIP entries; output
  can be opened by Excel / LibreOffice and round-trips through `parse`.
- CSV: `Sheet::to_csv` / `Sheet::from_csv` (RFC 4180, delimiter autodetect).
- Out of scope: ZIP64, encrypted packages, charts and macros.

```cpp
#include <CESL/String/excel.h>

cppstr::excel::Workbook wb;
wb.add_sheet("Data");
wb.sheet("Data").set("A1", cppstr::excel::Cell::string("name"));
wb.sheet("Data").set("B1", cppstr::excel::Cell::numeric(42));
wb.save("data.xlsx");
```

### `wpsword.h` — `CESL::wpsword`

Dependency-free input support for WPS Writer / Word documents (OOXML
WordprocessingML core subset):

- `Document::parse(bytes)` / `Document::load(path)` read `.docx` and OOXML
  `.wps` packages: ZIP central directory, stored + DEFLATE entries, CRC-32
  check, XML character references.
- `Block` sequence preserves document order; paragraphs carry `Run` fragments
  with bold / italic / underline marks and a normalized `ParagraphKind`
  (headings 1-6, quote, bullet / numbered list, code), plus tabs and breaks.
- Tables are exposed as rows of cells; `to_text()` produces plain text and
  `to_markdown()` produces CommonMark with GFM tables.
- Legacy binary `.doc` / `.wps` (OLE2) and encrypted packages are rejected
  with `Invalid_Format`.

```cpp
#include <CESL/String/wpsword.h>

auto doc = cppstr::wpsword::Document::load("notes.docx");
String text = static_cast<String>(doc.to_text());
String md = static_cast<String>(doc.to_markdown());
```

### `markdown.h` — `CESL::markdown`

Dependency-free Markdown reading and rendering (CommonMark-flavoured):

- `Document::parse` builds an ordered block tree: headings, paragraphs,
  fenced code, quotes, bullet / ordered lists, GFM tables and rules.
- Inline parsing covers emphasis, strong emphasis, code spans, links,
  images, backslash escapes and soft line breaks.
- `Block` and `Inline` expose `plain()`, `html()` and `markdown()`; the
  document offers `to_text()`, `to_html()` and `to_markdown()`.
- `Document::from_wpsword` converts a `CESL::wpsword::Document` into this
  model, preserving headings, emphasis, lists, code and tables.

```cpp
#include <CESL/String/markdown.h>

auto doc = cppstr::markdown::Document::parse(cppString("# Title\n\nText *em*."));
String html = static_cast<String>(doc.to_html());
```

### `translate.h` — `CESL::translate`

Offline dictionary translation with language detection and extensible pairs:

- `Translator::to_english` / `to_chinese` / `translate` use the built-in
  Chinese/English data; `Language::Auto` detects the source script and picks
  the counterpart language.
- Longest-match segmentation, ASCII word boundaries, case folding and
  punctuation-aware spacing produce readable sentences.
- `Dictionary` holds custom entries for any language pair, with `load_tsv`
  / `dump_tsv` for plain-text maintenance; custom entries override built-ins.
- `Translator::set_backend` delegates to an online service; an empty backend
  result falls back to the dictionary, so the module stays offline by default.
- 7.11.0 adds `online_translate` / `online_lookup` for real network queries:
  the whole sentence is sent to MyMemory (default) or Google via `csurl`,
  `OnlineOptions::fetch` allows a custom transport, and `enable_online`
  attaches it to a `Translator` with dictionary fallback.

```cpp
#include <CESL/String/translate.h>

cppstr::translate::Translator tr;
String en = static_cast<String>(tr.to_english("你好，世界！"));  // Hello, world!

cppstr::translate::enable_online(tr);  // full sentences via public API
String sentence = static_cast<String>(tr.to_english("今天天气很好，我们去公园吧。"));
```

### `cppString.h` — `CESL::basic_cppString`

```cpp
#include <CESL/String/cppString.h>

CESL::String s = "hello";          // basic_cppString<char>
cppstr::wcppString w(L"hello");         // basic_cppString<wchar_t>
w += L" world";
cppstr::u16cppString u(u"abc");         // basic_cppString<char16_t>

static_assert(std::is_same_v<CESL::String,
                             cppstr::basic_cppString<char>>);
```

The `char` specialisation keeps every historical method (numbers, regex,
UTF-8, encoding, predicates, ...). Other character types get the portable
core; instantiate `basic_cppString<CharT, Traits, Allocator>` directly when a
custom traits or allocator type is needed.

### `coloroutput.h` — `CESL::coloroutput`

ANSI SGR colour helpers for console output (`\033[...m`):

- `red`, `green`, `yellow`, `blue`, `magenta`, `cyan`, `white`, `gray`,
  `bold`, `underline` and `paint` wrap text and always append a reset.
- `prefix`, `prefix_rgb`, `prefix256` return raw SGR sequences; component
  values outside 0-255 are clamped.
- `set_enabled(false)` or `NO_COLOR` turns colour helpers into plain text;
  `FORCE_COLOR` overrides it. `enable_windows_virtual_terminal()` enables VT
  processing on Windows consoles.
- `ansi.h` remains the low-level counterpart for stripping codes, measuring
  visible width and padding CJK-aware coloured text.

```cpp
#include <CESL/String/coloroutput.h>

cppstr::coloroutput::enable_windows_virtual_terminal();
std::cout << cppstr::coloroutput::red("error") << '\n';
```

## Quick start

```cpp
#include <CESL/String/cppString.h>
#include <CESL/String/method.h>
#include <CESL/String/coding.h>
#include <CESL/String/utf8.h>
#include <CESL/String/json.h>
#include <CESL/String/csv.h>
#include <CESL/String/url.h>
#include <CESL/String/fmt.h>
#include <CESL/String/ansi.h>
#include <CESL/String/binary.h>
#include <CESL/String/file.h>
#include <CESL/String/regex.h>
#include <CESL/String/datetime.h>
#include <CESL/String/toml.h>
#include <CESL/String/macro.h>
#include <CESL/String/csurl.h>

using namespace cppstr;

cppString s = "hello world";
s.toUpper();                       // "HELLO WORLD"

auto parts = cppString{"a,b,c"}.split(',');   // {"a", "b", "c"}

cppString enc = coding::toBase64Url("secret"); // "c2VjcmV0"
cppString id  = uuid_v4();          // "f47ac10b-58cc-4372-a567-0e02b2c3d479"

cppString cjk = "中文测试";
utf8::length(cjk);                 // 4 (characters, not bytes)
utf8::sub(cjk, 1, 2);              // "文测"

auto doc  = csv::parse(cppString{"name,age\nAda,36\n"});
auto cell = doc.get(0, "age");     // "36"
auto uri  = url::Url{"https://example.com/a/b?q=1"};
auto next = uri.resolve("../c");   // "https://example.com/a/c"

cppString line = fmt::format("{:>8} {:#x} {:.2f}", "id", 255, 3.14159);
cppString safe = ansi::truncate(ansi::bold(cjk), 6);  // width-safe, style closed

binary::Writer w;
w.u16(0x4D5A).cstring(String{"cppString"}).varint(300);
binary::Reader r{w.data()};
auto magic = r.u16();               // 0x4D5A
auto name  = r.cstring();           // "cppString"
auto count = r.varint();            // 300
cppString dump = binary::hex_dump(w.data());

file::write_text("notes.txt", cppString{"first\nsecond\n"});
auto lines = file::read_lines("notes.txt");   // {"first", "second"}
cppString digest = file::hash("notes.txt", "sha256");
for (const auto& e : file::list(".")) { /* sorted entries with size/type */ }

cppString swapped = cppstr::regex::replace_all("2024-02-29", R"((\d{4})-(\d{2})-(\d{2}))",
                                            "${3}/${2}/${1}");   // "29/02/2024"
auto fields = cppstr::regex::split("a, b ,  c", R"(\s*,\s*)");     // {"a", "b", "c"}

auto stamp = cppstr::datetime::parse("2024-02-29T12:34:56+08:00");
cppString shown = cppstr::datetime::format(*stamp, "%Y-%m-%d %H:%M %z");
cppString when  = cppstr::datetime::relative(cppstr::datetime::to_unix(*stamp),
                                         cppstr::datetime::unix_now());
```

## Building

Requires a C++23 compiler and CMake 3.20+. No third-party dependencies.

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
cmake --install build --prefix <prefix>
```

Consumers include headers with the package prefix and link the exported
target:

```cmake
find_package(cppString CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE cppString::cppString)
```

```cpp
#include <CESL/String/cppString.h>
#include <CESL/String/json.h>
```

Install places headers in `<prefix>/include/CESL/String/` (and no `.cpp` files),
the library in `<prefix>/lib/`, the package config in
`<prefix>/lib/cmake/CESL/` and the license in
`<prefix>/share/cppString/copyright`. The `src/` tree is used only to build the
library and is not part of the installed package.

### vcpkg / 提交 vcpkg

An overlay / upstream port can use `vcpkg_cmake_config_fixup`:

```cmake
vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO Xiaosunhub/cppString
    REF v13.1.0
    SHA512 <sha512 of the release tarball>
)
vcpkg_cmake_configure(SOURCE_PATH "${SOURCE_PATH}")
vcpkg_cmake_install()
vcpkg_cmake_config_fixup(CONFIG_PATH lib/cmake/CESL)
vcpkg_install_copyright(FILE_LIST "${SOURCE_PATH}/LICENSE")
file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/include")
```

Port names must be lowercase (for example `cppstring`). Reviewers usually ask
about licensing and provenance — see [ORIGINALITY.md](ORIGINALITY.md).

构建需要 C++23 编译器与 CMake 3.20+，无第三方依赖；安装后用
`#include <CESL/String/xxx.h>`，链接 `CESL::CESL`。
1955 项断言的本地测试套件 `testCppString.cpp` 位于 `Project1/Project1/`
（不入库），由本地 `release.bat` 门禁脚本在每次发布前编译运行。

## Repository layout

Public headers live in sixteen thematic directories under `include/CESL/`
(`String/`, `Thread/`, `Container/`, `Algorithm/`, `Memory/`, `IO/`, `Data/`,
`Meta/`, `Utility/`, `Network/`, `Math/`, `Time/`, `System/`, `Encoding/`,
`Crypto/`, `Test/`) plus the legacy `Text/`, `Document/`, `Interop/` trees and
four root headers (`CESL.h`, `Version.h`, `Config.h`, `Export.h`);
implementations live in `src/`. The public
include tree contains **only `.h` files**: consumers add just `<prefix>/include`
and write `#include <CESL/String/cppString.h>` (a compatibility shim) or
`#include <CESL/Thread/thread.h>` directly. No `.cpp` is installed. The full
public tree is listed in the committed [structure.txt](structure.txt) manifest.
The local `Project1/` Visual Studio workspace
(project/solution, IDE settings, test harness, `release.bat`) is **never
committed**; the release script mirrors the full `include/CESL/` tree and
`src/` before each push. The local workspace uses the same split.

头文件统一放在 `include/CESL/` 下的十个主题目录中，实现文件统一放在 `src/`。
公开 include 目录**只含 `.h`**：用户只需把 `<prefix>/include` 加入搜索路径，
写 `#include <CESL/String/cppString.h>`（兼容转发）或直接写
`#include <CESL/Thread/thread.h>`，无需（也不会）看到任何 `.cpp`。
本地 `Project1/`（VS 工程、测试文件、`release.bat`）不入库，本地工程同样按
头文件 / 实现分目录，`release.bat` 发布前镜像整个 `include/CESL/` 与 `src/`。

```
├── CMakeLists.txt                  # build, install, package export
├── cmake/
│   └── CESLConfig.cmake.in
├── include/CESL/                    # 82 public headers in 10 thematic dirs
│   ├── String/                      # core + 40 compatibility forwarding shims
│   ├── Thread/                      # spin lock, latch, barrier, semaphore
│   ├── Container/                   # small_vector, flat_map, flat_set, ring_buffer
│   ├── Algorithm/                   # search, checksum, binary parsing
│   ├── Data/                        # json, toml, csv, ini, xml, zip
│   ├── Text/                        # datetime, markdown, translate
│   ├── IO/                          # file, path, exec, url, csurl
│   ├── Document/                    # excel, wpsword, pdf
│   ├── Meta/                        # concepts, type traits, utility
│   └── Interop/                     # langcvt family (py/js/java/c/c++/rust/c#)
│   ├── cppString.h                # core class, version macros, exceptions
│   ├── utf8.h                     # UTF-8, display width, BOM helpers
│   ├── algorithm.h                # KMP/Rabin-Karp search, LCS, permutations, RLE
│   ├── strcct.h                   # compile-time string concepts, concat/join helpers
│   ├── excel.h                    # .xlsx workbook read/write (ZIP + OOXML)
│   ├── wpsword.h                  # WPS Writer / Word .docx parser (ZIP + OOXML)
│   ├── markdown.h                 # Markdown reader/writer, HTML renderer
│   ├── translate.h                # offline dictionary translation (zh/en + custom)
│   ├── coloroutput.h              # ANSI SGR console colours + Windows VT mode
│   ├── pdf.h                      # PDF read/edit: xref, FlateDecode, text, save
│   ├── cppString_view.h           # std::string_view-aligned non-owning view
│   ├── zip.h                      # ZIP archives: central dir, CRC, inflate, write
│   ├── xml.h                      # XML DOM: entities, CDATA, path queries, dump
│   ├── coding.h                   # base64/base32/base58/hex/radix, ciphers, morse
│   ├── method.h                   # text utilities, diff, padding/repetition
│   ├── path.h                     # path manipulation
│   ├── checksum.h                 # CRC-32, FNV-1a, Adler-32, MD5, SHA-256, HMAC
│   ├── validate.h                 # IP/email/UUID/URL/MAC/Luhn/slug/CIDR
│   ├── semver.h                   # semantic versioning
│   ├── json.h                     # JSON Value, parser, pointer, merge patch
│   ├── table.h                    # ASCII table rendering (CJK-aware)
│   ├── argparse.h                 # command-line argument parser
│   ├── csv.h                      # RFC 4180 CSV documents
│   ├── ini.h                      # INI configuration files
│   ├── url.h                      # RFC 3986 URI parsing and resolution
│   ├── unicode.h                  # case folding, width, transliteration, NFC/NFD
│   ├── fmt.h                      # type-safe text formatting
│   ├── ansi.h                     # ANSI/terminal escape helpers
│   ├── binary.h                   # raw byte parsing: Reader/Writer, hex dump
│   ├── file.h                     # filesystem ops, text/byte I/O, hashes
│   ├── regex.h                    # regular expressions: match, replace, split
│   ├── datetime.h                 # ISO 8601, Unix time, calendar arithmetic
│   ├── exec.h                     # external command execution, output capture
│   ├── toml.h                     # TOML 1.0 core subset reader/writer
│   ├── macro.h                    # header-only compile-time macro layer
│   ├── csurl.h                    # HTTP/HTTPS web page reader (WinHTTP / POSIX)
│   └── langcvt/                   # langcvt public headers (8 × .h)
│       ├── langcvt.h              # shared Result / Options / argv runner + compile pipeline
│       ├── pycvt.h                # Python code execution
│       ├── Javacvt.h              # Java single-file source execution
│       ├── jscvt.h                # JavaScript (Node.js) code execution
│       ├── ccvt.h                 # C compile-and-run
│       ├── cppcvt.h               # C++ compile-and-run
│       ├── rustcvt.h              # Rust compile-and-run
│       └── c#cvt.h                # C# compile-and-run (namespace cppstr::csharpcvt)
├── src/                           # 43 implementation files (never installed)
├── structure.txt                  # committed listing of the public include tree
├── ORIGINALITY.md                 # source provenance / 原创性声明
├── README.md
├── LICENSE
└── .gitignore
```

The 1955-assertion test suite (`testCppString.cpp`) is used by the local build
gate but is intentionally kept out of the published repository.

## License / 许可

[MIT](LICENSE) © 2025-2026 Ender_ — source provenance: [ORIGINALITY.md](ORIGINALITY.md).
源码来源与合规说明见 `ORIGINALITY.md`。
