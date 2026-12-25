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

    // MISA77_VERSION_NUMBER of the library that is running.
    uint32_t misa77_version_number(void);

    // Returns 0 if `level` is not a valid level, or `src_size` is larger than 1e15.
    uint64_t misa77_compress_bound(uint64_t src_size, int level);

    // Returns the number of bytes written to `dst`, and 0 on failure.
    uint64_t misa77_compress(const uint8_t* src, uint64_t src_size, uint8_t* dst, uint64_t dst_cap, int level);

    // Reads the decompressed size from the header into `*size` and returns 1. Returns 0 if
    // `src_size` is too small to hold a header. The value is not validated: check it before
    // allocating memory for untrusted input.
    int misa77_decompressed_size(const uint8_t* src, uint64_t src_size, uint64_t* size);

    // Minimum `dst_cap` for misa77_decompress, given the original size.
    uint64_t misa77_decompressed_buffer_bound(uint64_t size);

    // Returns the number of bytes written to `dst`, and 0 on failure. An empty original also
    // gives 0; misa77_decompressed_size tells the two apart.
    // `src_size` must be exactly what misa77_compress returned. There is no checksum, so a
    // truncated or corrupted stream is not guaranteed to be rejected.
    uint64_t misa77_decompress(const uint8_t* src, uint64_t src_size, uint8_t* dst, uint64_t dst_cap);

#ifdef __cplusplus
}
#endif

#endif /* MISA77_C_H */
