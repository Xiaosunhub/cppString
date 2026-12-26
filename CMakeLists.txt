# SPDX-License-Identifier: MIT
# Copyright (c) 2025-2026 Ender_

cmake_minimum_required(VERSION 3.20)

project(CESL
    VERSION 13.0.0
    DESCRIPTION "C++ Enhanced Support Library - modern C++23 utility modules"
    HOMEPAGE_URL "https://github.com/Xiaosunhub/cppString"
    LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# Root headers (CESL.h, Version.h, Config.h, Export.h) plus 19 thematic
# directories under include/CESL/<Category>/: String, Thread, Container,
# Algorithm, Memory, IO, Data, Meta, Utility, Network, Math, Time, System,
# Encoding, Crypto, Test, Text, Document, Interop. Old <CESL/String/xxx.h>
# paths remain as forwarding shims.
# Implementations live in src/. Consumers add <prefix>/include and write
# #include <CESL/Category/xxx.h>.
file(GLOB CESL_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE CESL_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/*.h")

if(NOT CESL_SOURCES)
    message(FATAL_ERROR "No CESL sources found in src/")
endif()

add_library(CESL ${CESL_SOURCES})
add_library(CESL::CESL ALIAS CESL)

target_compile_features(CESL PUBLIC cxx_std_23)
target_include_directories(CESL
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    PRIVATE
        # Implementation files include their own headers by bare name.
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/String>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Thread>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Container>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Algorithm>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Data>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Text>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/IO>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Document>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Meta>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Interop>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Memory>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Utility>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Network>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Math>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Time>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/System>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Encoding>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Crypto>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/CESL/Test>)

if(BUILD_SHARED_LIBS)
    target_compile_definitions(CESL PUBLIC CESL_BUILD_SHARED)
    target_compile_definitions(CESL PRIVATE CESL_EXPORTS)
    set_target_properties(CESL PROPERTIES
        CXX_VISIBILITY_PRESET hidden
        VISIBILITY_INLINES_HIDDEN ON)
endif()

set_target_properties(CESL PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    POSITION_INDEPENDENT_CODE ON)

if(MSVC)
    target_compile_options(CESL PRIVATE /utf-8 /W4 /WX-)
else()
    target_compile_options(CESL PRIVATE -Wall -Wextra -Wno-unused-parameter)
endif()

# GCC before 9 keeps std::filesystem in a separate library.
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(CESL PUBLIC stdc++fs)
endif()

# csurl.cpp uses WinHTTP on Windows (no curl / third-party dependency).
# PUBLIC so consumers linking the static library also pick up the system lib.
if(WIN32)
    target_link_libraries(CESL PUBLIC winhttp)
    # Network/socket.h uses Winsock2 (MSVC also has #pragma comment(lib,...)).
    target_link_libraries(CESL PUBLIC ws2_32)
endif()

# ---- installation / package config (vcpkg friendly) ----

install(TARGETS CESL
    EXPORT CESLTargets
    ARCHIVE  DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY  DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME  DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/include/CESL"
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.h")

install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE"
    DESTINATION ${CMAKE_INSTALL_DATADIR}/CESL
    RENAME copyright)

set(CESL_CMAKE_DIR "${CMAKE_INSTALL_LIBDIR}/cmake/CESL")

install(EXPORT CESLTargets
    FILE CESLTargets.cmake
    NAMESPACE CESL::
    DESTINATION ${CESL_CMAKE_DIR})

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/CESLConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/CESLConfig.cmake"
    INSTALL_DESTINATION ${CESL_CMAKE_DIR})

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/CESLConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/CESLConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/CESLConfigVersion.cmake"
    DESTINATION ${CESL_CMAKE_DIR})
