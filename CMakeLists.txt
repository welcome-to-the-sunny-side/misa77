cmake_minimum_required(VERSION 3.20)

# The version lives in the public header (so re-configure when it changes).
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS include/misa77/misa77.h)
file(STRINGS include/misa77/misa77.h MISA77_VERSION_DEFINES
     REGEX "#define MISA77_VERSION_(MAJOR|MINOR|PATCH) ")
string(REGEX REPLACE "[^;]*_(MAJOR|MINOR|PATCH) +([0-9]+)[^;]*" "\\2"
       MISA77_VERSION "${MISA77_VERSION_DEFINES}")
string(REPLACE ";" "." MISA77_VERSION "${MISA77_VERSION}")

project(misa77 VERSION ${MISA77_VERSION} LANGUAGES CXX)

# compile_commands.json for clangd / IDE tooling.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Default build type" FORCE)
endif()

# MISA77_MARCH is the -march for the ISA-independent files (the dispatchers and the CLI) and
# the base for the AVX2 file. The default is the architecture's baseline, so that one binary
# runs on every 64-bit x86 / ARMv8 CPU and picks its code path at run time.
# -DMISA77_MARCH=native builds for the build machine only, and the result may not run elsewhere.
if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|amd64")
    set(MISA77_MARCH_DEFAULT "x86-64")
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64|ARM64")
    set(MISA77_MARCH_DEFAULT "armv8-a")
else()
    set(MISA77_MARCH_DEFAULT "")
endif()
set(MISA77_MARCH "${MISA77_MARCH_DEFAULT}" CACHE STRING "-march for the misa77 dispatchers/CLI")

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# Headers are listed so that IDEs index them, only the .cpp (and .S) files are compiled.
add_library(misa77
    src/codebook.h
    src/format.h
    src/util.h
    src/suffix/sais.h
    src/decompressor_zoo/light_safe_dimpl.h
    src/decompressor_zoo/light_safe_kernels/kernel.h
    src/decompressor_zoo/light_safe_kernels/x86_64.inc
    src/decompressor_zoo/light_safe_kernels/aarch64.inc
    src/decompressor_zoo/heavy_safe_dimpl.h
    src/decompressor_zoo/heavy_safe_kernels/kernel.h
    src/decompressor_zoo/heavy_safe_kernels/x86_64.inc
    src/decompressor_zoo/heavy_safe_kernels/aarch64.inc
    src/decompressor_zoo/entropy_safe_dimpl.h
    src/decompressor_zoo/entropy_safe_kernels/kernel.h
    src/decompressor_zoo/entropy_safe_kernels/x86_64.inc
    src/decompressor_zoo/entropy_safe_kernels/aarch64.inc
    src/entropy/huffman_decoder.h
    src/entropy/huffman_encoder.h
    src/entropy/block_coder.h
    src/entropy/hash_tables.h
    src/decompress_dispatch.h
    src/compressor_zoo/light_blitz_cimpl.h
    src/compressor_zoo/light_swift_cimpl.h
    src/compressor_zoo/light_loose_cimpl.h
    src/compressor_zoo/light_keen_cimpl.h
    src/compressor_zoo/light_optimal_cimpl.h
    src/compressor_zoo/heavy_optimal_cimpl.h
    src/compressor_zoo/entropy_optimal_cimpl.h
    src/compressor_zoo/entropy_fast_cimpl.h
    src/compressor_zoo/entropy_mid_cimpl.h
    src/compress_dispatch.h
    src/compress.cpp
    src/decompress.cpp
    src/misa77_c.cpp
    src/isa/lib_sse2.h
    src/isa/lib_avx2.h
    src/isa/lib_neon.h
    src/isa/lib_portable.h
    src/isa/target_portable.cpp
    src/experimental/params.h
    src/experimental/ecompress_dispatch.h
    src/experimental/ecompress_impl.h
    src/experimental/ecompress.cpp
    src/experimental/isa/etarget_portable.cpp)

add_library(misa77::misa77 ALIAS misa77)

target_include_directories(misa77 PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories(misa77 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_features(misa77 PUBLIC cxx_std_20)
target_compile_options(misa77 PRIVATE -Wall -Wextra -Wpedantic)
if(MISA77_MARCH)
    target_compile_options(misa77 PRIVATE -march=${MISA77_MARCH})
endif()

# x86-64 picks its code path at run time. The codecs are compiled once per ISA, one file each,
# and compress.cpp / decompress.cpp choose between them from CPUID:
#   target_avx2.cpp      MISA77_MARCH plus -mavx2
#   target_sse2.cpp      pinned to -march=x86-64
#   target_portable.cpp  pinned to -march=x86-64 (no intrinsics)
# The pins ignore MISA77_MARCH on purpose, as a CPU without AVX2 must be able to run the SSE2
# and portable paths.
#
# !!! DO NOT REORDER: each SSE2 file must stay ABOVE its AVX2 file in target_sources below. !!!
#
# Code that is not specific to one ISA (inline helpers, std::vector members, ...) is compiled
# in every one of these files under the same symbol name. The linker keeps a single copy,
# taken from the object it loads first, and every path then calls that copy. With an AVX2
# file first, the SSE2 path calls AVX2 code and dies with SIGILL on a CPU without AVX2.
# With the SSE2 file first, the copy kept is baseline code, which every path can run.
#
# For the same reason:
#   - do NOT enable LTO for this library;
#   - a build that does not use this file must also put target_sse2 (or target_portable)
#     ahead of target_avx2 on its link line or in its archive.
if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|amd64")
    target_sources(misa77 PRIVATE
        src/isa/target_sse2.cpp
        src/isa/target_avx2.cpp
        src/experimental/isa/etarget_sse2.cpp
        src/experimental/isa/etarget_avx2.cpp)
    set_source_files_properties(
        src/isa/target_avx2.cpp src/experimental/isa/etarget_avx2.cpp
        PROPERTIES COMPILE_OPTIONS "-mavx2")
    set_source_files_properties(
        src/isa/target_sse2.cpp src/isa/target_portable.cpp
        src/experimental/isa/etarget_sse2.cpp src/experimental/isa/etarget_portable.cpp
        PROPERTIES COMPILE_OPTIONS "-march=x86-64")
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64|ARM64")
    # NEON is part of the AArch64 baseline, so there is no run-time choice here: the NEON
    # path is always used. Pinned like the x86 fallbacks.
    target_sources(misa77 PRIVATE src/isa/target_neon.cpp)
    set_source_files_properties(
        src/isa/target_neon.cpp src/isa/target_portable.cpp
        src/experimental/isa/etarget_portable.cpp
        PROPERTIES COMPILE_OPTIONS "-march=armv8-a")
endif()

# Hand-written assembly decode kernels. On by default and used wherever one exists for the
# target. If either `-DMISA77_ASM=OFF` or a kernel isn't present, C++ decoders are used.
# Currently: x86-64 ELF targets and AArch64 ELF / Mach-O targets, with a GNU-style compiler driver.
option(MISA77_ASM "Use the assembly decode kernels where available" ON)
set(MISA77_ASM_ACTIVE OFF)
set(MISA77_ASM_ARCH "")
if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|amd64" AND UNIX AND NOT APPLE)
    set(MISA77_ASM_ARCH "x86_64")
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64|ARM64" AND UNIX
       AND NOT CMAKE_OSX_ARCHITECTURES MATCHES "x86_64")
    # not for a macOS build that targets x86-64 (alone or in a universal binary)
    set(MISA77_ASM_ARCH "aarch64")
endif()
if(MISA77_ASM AND MISA77_ASM_ARCH AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    include(CheckLanguage)
    check_language(ASM)
    if(CMAKE_ASM_COMPILER)
        enable_language(ASM)
        set(MISA77_ASM_ACTIVE ON)
    endif()
endif()
if(MISA77_ASM_ACTIVE)
    if(MISA77_ASM_ARCH STREQUAL "x86_64")
        target_sources(misa77 PRIVATE
            src/decompressor_zoo/light_safe_kernels/x86_64_avx2.S
            src/decompressor_zoo/light_safe_kernels/x86_64_sse2.S
            src/decompressor_zoo/heavy_safe_kernels/x86_64_avx2.S
            src/decompressor_zoo/heavy_safe_kernels/x86_64_sse2.S
            src/decompressor_zoo/entropy_safe_kernels/x86_64_avx2.S
            src/decompressor_zoo/entropy_safe_kernels/x86_64_sse2.S)
    else()
        target_sources(misa77 PRIVATE
            src/decompressor_zoo/light_safe_kernels/aarch64_neon.S
            src/decompressor_zoo/heavy_safe_kernels/aarch64_neon.S
            src/decompressor_zoo/entropy_safe_kernels/aarch64_neon.S)
    endif()
    target_compile_definitions(misa77 PRIVATE MISA77_ASM_KERNELS=1)
endif()
message(STATUS "misa77: assembly decode kernels: ${MISA77_ASM_ACTIVE}")

option(MISA77_BUILD_CLI "Build the misa command-line tool" ON)
# The CLI maps its files with POSIX calls, so it is not built on Windows.
if(MISA77_BUILD_CLI AND WIN32)
    message(STATUS "misa77: command-line tool: not built on Windows")
    set(MISA77_BUILD_CLI OFF)
endif()
if(MISA77_BUILD_CLI)
    add_executable(misa77_cli app/misa77_cli.cpp)
    set_target_properties(misa77_cli PROPERTIES OUTPUT_NAME misa)
    target_link_libraries(misa77_cli PRIVATE misa77)
    if(MISA77_MARCH)
        target_compile_options(misa77_cli PRIVATE -march=${MISA77_MARCH})
    endif()
    install(TARGETS misa77_cli)
endif()

# Install rules, so that a consumer can do:
#   find_package(misa77 CONFIG REQUIRED)
#   target_link_libraries(app PRIVATE misa77::misa77)
# misa77 has no dependencies, so the exported targets file is the whole package config.
install(TARGETS misa77 EXPORT misa77Config)
install(DIRECTORY include/misa77 DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT misa77Config
        NAMESPACE misa77::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/misa77)
# The formats are unstable before 1.0, so a request for 0.7 is not met by 0.8.
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/misa77ConfigVersion.cmake
    COMPATIBILITY SameMinorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/misa77ConfigVersion.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/misa77)

option(MISA77_BUILD_TESTS "Build misa77 tests" ON)
if(MISA77_BUILD_TESTS)
    enable_testing()
    add_executable(misa77_roundtrip tests/roundtrip.cpp)
    target_link_libraries(misa77_roundtrip PRIVATE misa77)
    # the hand-built heavy and entropy streams need the codebooks
    target_include_directories(misa77_roundtrip PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    add_test(NAME roundtrip COMMAND misa77_roundtrip)

    # the C interface, compiled as C and linked with the C++ driver
    enable_language(C)
    add_executable(misa77_c_api tests/c_api.c)
    set_target_properties(misa77_c_api PROPERTIES LINKER_LANGUAGE CXX)
    target_link_libraries(misa77_c_api PRIVATE misa77)
    add_test(NAME c_api COMMAND misa77_c_api)
endif()
