/* The C interface, compiled as C. */
#include "misa77/misa77_c.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(x)                                                                                                       \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(x))                                                                                                      \
        {                                                                                                              \
            fprintf(stderr, "c_api: line %d: %s (level %d)\n", __LINE__, #x, level);                                   \
            return 1;                                                                                                  \
        }                                                                                                              \
    } while (0)

int main(void)
{
    static const int levels[] = {1, 2, 3, 4, 5, 6, 11, 12, 13};
    static uint8_t src[100000], out[sizeof src + 4096];
    uint64_t size = 0;
    int level = 0;
    size_t i, k;

    for (i = 0; i < sizeof src; ++i)
        src[i] = (uint8_t)("misa77 c api "[i % 13] + i / 5000);

    CHECK(misa77_version_number() > 0);

    for (k = 0; k < sizeof levels / sizeof *levels; ++k)
    {
        uint64_t bound, len;
        uint8_t* comp;

        level = levels[k];
        bound = misa77_compress_bound(sizeof src, level);
        CHECK(bound > 0);
        comp = (uint8_t*)malloc((size_t)bound);
        CHECK(comp != NULL);
        len = misa77_compress(src, sizeof src, comp, bound, level);
        CHECK(len > 0 && len <= bound);
        CHECK(misa77_decompressed_size(comp, len, &size) == 1 && size == sizeof src);
        CHECK(misa77_decompressed_buffer_bound(size) >= size);
        CHECK(misa77_decompressed_buffer_bound(size) <= sizeof out);
        CHECK(misa77_decompress(comp, len, out, misa77_decompressed_buffer_bound(size)) == sizeof src);
        CHECK(memcmp(src, out, sizeof src) == 0);
        /* failures */
        CHECK(misa77_decompress(comp, len, out, sizeof src - 1) == 0);
        CHECK(misa77_decompress(comp, 4, out, sizeof out) == 0);
        CHECK(misa77_compress(src, sizeof src, comp, 8, level) == 0);
        free(comp);
    }

    /* an empty original: decompress returns 0 on success too */
    for (k = 0; k < sizeof levels / sizeof *levels; ++k)
    {
        uint8_t comp[256];
        uint64_t len;

        level = levels[k];
        CHECK(misa77_compress_bound(0, level) <= sizeof comp);
        len = misa77_compress(src, 0, comp, sizeof comp, level);
        CHECK(len > 0);
        CHECK(misa77_decompressed_size(comp, len, &size) == 1 && size == 0);
        CHECK(misa77_decompress(comp, len, out, sizeof out) == 0);
    }

    /* invalid levels, including ones that would wrap around in an int8_t */
    for (level = -1; level <= 600; ++level)
    {
        const int ok = (level >= 1 && level <= 6) || (level >= 11 && level <= 13);
        CHECK((misa77_compress_bound(100, level) != 0) == ok);
    }
    level = 259;
    CHECK(misa77_compress(src, 100, out, sizeof out, level) == 0);
    CHECK(misa77_decompressed_size(src, 7, &size) == 0);

    puts("c_api OK");
    return 0;
}
