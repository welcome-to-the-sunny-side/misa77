/* misa77 - A codec optimized for decompression throughput
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Shreyas Ghildiyal <nonadhocproblems@gmail.com>
 *
 * C interface, for C programs and for FFI. Each function forwards to the C++ function of
 * the same name in misa77.h, see there for details. No exception crosses this interface.
 * Link with the C++ runtime (when linking a static misa77 from C, use the C++ driver).
 */

#ifndef MISA77_C_H
#define MISA77_C_H

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

    /* MISA77_VERSION_NUMBER of the library that is running. */
    uint32_t misa77_version_number(void);

    /* Upper-bound on compressed size (in bytes) for any input of size `src_size` bytes.
    Use to size destination buffer. The bound depends on the format `level` emits, so
    pass the same `level` you will pass to `misa77_compress`.
    Returns 0 if `level` is not a valid level, or if `src_size` is larger than 1e15. */
    uint64_t misa77_compress_bound(uint64_t src_size, int level);

    /* Returns number of bytes written to `dst`, and 0 on failure.
    `level` selects the compressor to be used. It's a failure if it is not a valid level, or if
    `src_size` is larger than 1e15.
    Valid levels are 1 to 6 (pure LZ) and 11 to 13 (LZ + Entropy). Pure LZ levels emit the light
    format, except for 6, which emits the heavy format. LZ + Entropy levels emit the entropy format.
    `src` and `dst` must not overlap. */
    uint64_t misa77_compress(const uint8_t* src, uint64_t src_size, uint8_t* dst, uint64_t dst_cap, int level);

    /* Returns the exact size (in bytes) of the file that the given compressed file will be
    decompressed to.
    Only call this on buffers that were compressed in the misa77 format, as it
    requires the size of the buffer to be >= 8. */
    uint64_t misa77_decompressed_size(const uint8_t* src);

    /* Returns minimum size of buffer required to decompress a compressed file that corresponds to an
    original file of `src_size` bytes.
    Usage: misa77_decompressed_buffer_bound(misa77_decompressed_size(src)) */
    uint64_t misa77_decompressed_buffer_bound(uint64_t src_size);

    /* Returns number of bytes written to `dst`, and 0 on failure (an empty original also gives 0).
    If the stream in `src` doesn't correspond to a valid misa77 stream, the function terminates
    gracefully (no UB).
    `src_size` must be the exact size of the compressed stream (what `misa77_compress` returned), and
    not just the size of the buffer that holds it.
    `src` and `dst` must not overlap. */
    uint64_t misa77_decompress(const uint8_t* src, uint64_t src_size, uint8_t* dst, uint64_t dst_cap);

#ifdef __cplusplus
}
#endif

#endif /* MISA77_C_H */
