// misa77 - A codec optimized for decompression throughput
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Shreyas Ghildiyal <nonadhocproblems@gmail.com>

#include "misa77/misa77_c.h"

#include "misa77/misa77.h"

namespace
{
    // Checked before narrowing to int8_t, so that e.g. 259 is not taken for 3.
    bool valid(int level)
    {
        return misa77::config::valid_level(level);
    }

    misa77::config make_config(int level)
    {
        return misa77::config(static_cast<int8_t>(level));
    }
} // namespace

extern "C"
{
    uint32_t misa77_version_number(void)
    {
        return MISA77_VERSION_NUMBER;
    }

    uint64_t misa77_compress_bound(uint64_t src_size, int level)
    {
        if (not valid(level) or src_size > misa77::max_src_size)
            return 0;
        return misa77::compress_bound(src_size, make_config(level));
    }

    uint64_t misa77_compress(const uint8_t* src, uint64_t src_size, uint8_t* dst, uint64_t dst_cap, int level)
    {
        if (not valid(level) or src_size > misa77::max_src_size)
            return 0;
        // The higher levels allocate working memory.
        try
        {
            return misa77::compress(src, src_size, dst, dst_cap, make_config(level));
        }
        catch (...)
        {
            return 0;
        }
    }

    int misa77_decompressed_size(const uint8_t* src, uint64_t src_size, uint64_t* size)
    {
        if (src_size < 8)
            return 0;
        *size = misa77::decompressed_size(src);
        return 1;
    }

    uint64_t misa77_decompressed_buffer_bound(uint64_t size)
    {
        return misa77::decompressed_buffer_bound(size);
    }

    uint64_t misa77_decompress(const uint8_t* src, uint64_t src_size, uint8_t* dst, uint64_t dst_cap)
    {
        try
        {
            return misa77::decompress(src, src_size, dst, dst_cap);
        }
        catch (...)
        {
            return 0;
        }
    }
} // extern "C"
