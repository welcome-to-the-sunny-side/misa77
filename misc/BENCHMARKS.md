## Cross-Platform Results

Let's first see some cross-platform results for the [Silesia Corpus](https://sun.aei.polsl.pl//~sdeor/corpus/silesia.zip).

Note:

1. "Ratio" ahead is equal to `((compressed size)/(original)) * 100` (so lower is better).
2. misa77 has been merged into [lzbench](https://github.com/inikep/lzbench/) and [TurboBench](https://github.com/powturbo/TurboBench). The results below have been produced using lzbench, and can be reproduced through both benchmarking harnesses.
3. In the tables ahead, rows are grouped by codec family, and ordered from lowest to highest effort level within each family. The recommended misa77 levels are in bold.
4. lzbench lists misa77 as two codecs, as its levels are not contiguous. `misa77` is levels 1 to 6 and `misa77ec` is levels 11 to 13.
5. The Intel and Apple tables are from 0.9.0. The AMD table is still that of 0.8.0 (see the note above it).

---

### Intel x86-64

Details:

- CPU: Intel(R) Core(TM) i7-14650HX (@2.2 GHz) (Intel Turbo disabled).
- Single threaded, pinned to a single performance core.
- CPU governor set to `performance`, uncore frequency pinned at its maximum.

| Compressor name     | Compression | Decompress. | Ratio | Filename    |
| ------------------- | ----------- | ----------- | ----- | ----------- |
| misa77 0.9.0 -1     |    233 MB/s |   4495 MB/s | 46.74 | silesia.tar |
| misa77 0.9.0 -2     |    168 MB/s |   5157 MB/s | 44.28 | silesia.tar |
| **misa77 0.9.0 -3** | **71.9 MB/s** | **5909 MB/s** | **42.59** | silesia.tar |
| misa77 0.9.0 -4     |   42.9 MB/s |   5227 MB/s | 40.33 | silesia.tar |
| misa77 0.9.0 -5     |   10.6 MB/s |   5160 MB/s | 37.76 | silesia.tar |
| misa77 0.9.0 -6     |   1.79 MB/s |   5334 MB/s | 32.34 | silesia.tar |
| **misa77ec 0.9.0 -11** | **33.1 MB/s** | **2445 MB/s** | **27.38** | silesia.tar |
| **misa77ec 0.9.0 -12** | **5.81 MB/s** | **2496 MB/s** | **25.83** | silesia.tar |
| **misa77ec 0.9.0 -13** | **1.39 MB/s** | **2633 MB/s** | **24.82** | silesia.tar |
| lz4 1.11.0          |    383 MB/s |   2551 MB/s | 47.32 | silesia.tar |
| lz4hc 1.11.0 -9     |   21.2 MB/s |   2480 MB/s | 36.75 | silesia.tar |
| lz4hc 1.11.0 -12    |   7.80 MB/s |   2563 MB/s | 36.45 | silesia.tar |
| lzav 7.2 -1         |    341 MB/s |   1697 MB/s | 39.23 | silesia.tar |
| lzav 7.2 -2         |   69.6 MB/s |   1719 MB/s | 34.54 | silesia.tar |
| zxc 1.0.0 -3        |    122 MB/s |   3719 MB/s | 46.59 | silesia.tar |
| zxc 1.0.0 -5        |   54.5 MB/s |   3250 MB/s | 40.81 | silesia.tar |
| zxc 1.0.0 -7        |   5.11 MB/s |   1989 MB/s | 33.09 | silesia.tar |
| zstd 1.5.7 -1       |    297 MB/s |    905 MB/s | 34.54 | silesia.tar |
| zstd 1.5.7 -5       |   98.6 MB/s |    853 MB/s | 29.60 | silesia.tar |
| zstd 1.5.7 -11      |   26.7 MB/s |    976 MB/s | 27.35 | silesia.tar |
| zstd 1.5.7 -15      |   6.86 MB/s |    997 MB/s | 26.83 | silesia.tar |
| zstd 1.5.7 -19      |   2.32 MB/s |    870 MB/s | 24.93 | silesia.tar |
| zstd 1.5.7 -22      |   1.51 MB/s |    813 MB/s | 24.67 | silesia.tar |
| zlib 1.4 -9         |   7.41 MB/s |    199 MB/s | 31.91 | silesia.tar |
| libdeflate 1.26 -12 |   3.08 MB/s |    599 MB/s | 30.51 | silesia.tar |
| brotli 1.2.0 -5     |   40.5 MB/s |    284 MB/s | 28.11 | silesia.tar |
| brotli 1.2.0 -8     |   12.7 MB/s |    309 MB/s | 26.96 | silesia.tar |
| xz 5.8.4 -6         |   2.30 MB/s |   78.1 MB/s | 23.35 | silesia.tar |
| xz 5.8.4 -9         |   2.01 MB/s |   79.1 MB/s | 23.01 | silesia.tar |
| bzip3 1.5.4 -5      |   9.38 MB/s |   9.79 MB/s | 22.29 | silesia.tar |
| bzip2 1.0.8 -9      |   9.11 MB/s |   26.7 MB/s | 25.75 | silesia.tar |

---

### Apple M4 Pro (ARM64)

Details:

- CPU: Apple M4 Pro.
- Single threaded.

| Compressor name     | Compression | Decompress. | Ratio | Filename    |
| ------------------- | ----------- | ----------- | ----- | ----------- |
| misa77 0.9.0 -1     |    620 MB/s |  13071 MB/s | 46.74 | silesia.tar |
| misa77 0.9.0 -2     |    429 MB/s |  15359 MB/s | 44.28 | silesia.tar |
| **misa77 0.9.0 -3** | **184 MB/s** | **16455 MB/s** | **42.59** | silesia.tar |
| misa77 0.9.0 -4     |    115 MB/s |  14163 MB/s | 40.33 | silesia.tar |
| misa77 0.9.0 -5     |   19.7 MB/s |  13292 MB/s | 37.76 | silesia.tar |
| misa77 0.9.0 -6     |   4.23 MB/s |  13638 MB/s | 32.34 | silesia.tar |
| **misa77ec 0.9.0 -11** | **89.1 MB/s** | **6082 MB/s** | **27.38** | silesia.tar |
| **misa77ec 0.9.0 -12** | **15.7 MB/s** | **6301 MB/s** | **25.83** | silesia.tar |
| **misa77ec 0.9.0 -13** | **3.45 MB/s** | **6512 MB/s** | **24.82** | silesia.tar |
| lz4 1.11.0          |   1058 MB/s |   6892 MB/s | 47.32 | silesia.tar |
| lz4hc 1.11.0 -9     |   55.8 MB/s |   6553 MB/s | 36.75 | silesia.tar |
| lz4hc 1.11.0 -12    |   20.7 MB/s |   6592 MB/s | 36.45 | silesia.tar |
| lzav 7.2 -1         |    790 MB/s |   4965 MB/s | 39.23 | silesia.tar |
| lzav 7.2 -2         |    207 MB/s |   4980 MB/s | 34.54 | silesia.tar |
| zxc 1.0.0 -3        |    294 MB/s |  12513 MB/s | 46.59 | silesia.tar |
| zxc 1.0.0 -5        |    127 MB/s |  10390 MB/s | 40.81 | silesia.tar |
| zxc 1.0.0 -7        |   11.8 MB/s |   6326 MB/s | 33.09 | silesia.tar |
| zstd 1.5.7 -1       |    777 MB/s |   1835 MB/s | 34.54 | silesia.tar |
| zstd 1.5.7 -5       |    244 MB/s |   1676 MB/s | 29.60 | silesia.tar |
| zstd 1.5.7 -11      |   65.9 MB/s |   1964 MB/s | 27.35 | silesia.tar |
| zstd 1.5.7 -15      |   14.6 MB/s |   2026 MB/s | 26.83 | silesia.tar |
| zstd 1.5.7 -19      |   5.39 MB/s |   1764 MB/s | 24.93 | silesia.tar |
| zstd 1.5.7 -22      |   3.53 MB/s |   1739 MB/s | 24.67 | silesia.tar |
| zlib 1.4 -9         |   21.9 MB/s |    530 MB/s | 31.91 | silesia.tar |
| libdeflate 1.26 -12 |   8.39 MB/s |   1385 MB/s | 30.51 | silesia.tar |
| brotli 1.2.0 -5     |    104 MB/s |    659 MB/s | 28.11 | silesia.tar |
| brotli 1.2.0 -8     |   34.6 MB/s |    730 MB/s | 26.96 | silesia.tar |
| xz 5.8.4 -6         |   5.37 MB/s |    153 MB/s | 23.35 | silesia.tar |
| xz 5.8.4 -9         |   4.40 MB/s |    155 MB/s | 23.01 | silesia.tar |
| bzip3 1.5.4 -5      |   14.6 MB/s |   23.7 MB/s | 22.29 | silesia.tar |
| bzip2 1.0.8 -9      |   22.6 MB/s |   70.1 MB/s | 25.75 | silesia.tar |

---

### AMD x86-64

<details>
<summary>Outdated: 0.8.0 results</summary>

**Outdated: these are 0.8.0 results, and use the 0.8.0 level numbers.** Levels -1, 0, 1, 2, 3, 4 and 5 below are levels 1, 2, 3, 4, 5, 6 and 13 of 0.9.0. Levels 11 and 12 did not exist, and the encoders of three levels (2, 3 and 13 in the 0.9.0 numbering) have been updated since.

Details:

- CPU: AMD Ryzen 7 260 (@3.8 GHz) (Frequency boost disabled).
- Single threaded.

| Compressor name   | Compression | Decompress. | Ratio | Filename    |
| ----------------- | ----------- | ----------- | ----- | ----------- |
| misa77 0.8.0 --1  |    403 MB/s |   6990 MB/s | 46.74 | silesia.tar |
| misa77 0.8.0 -0   |    297 MB/s |   7501 MB/s | 44.60 | silesia.tar |
| **misa77 0.8.0 -1** | **89.0 MB/s** | **8069 MB/s** | **42.64** | silesia.tar |
| misa77 0.8.0 -2   |   67.7 MB/s |   7411 MB/s | 40.33 | silesia.tar |
| misa77 0.8.0 -3   |   17.3 MB/s |   7199 MB/s | 37.76 | silesia.tar |
| **misa77 0.8.0 -4** | **2.47 MB/s** | **6802 MB/s** | **32.34** | silesia.tar |
| **misa77 0.8.0 -5** | **1.26 MB/s** | **2905 MB/s** | **24.75** | silesia.tar |
| lz4 1.11.0        |    737 MB/s |   4753 MB/s | 47.32 | silesia.tar |
| lz4hc 1.11.0 -9   |   37.0 MB/s |   4496 MB/s | 36.74 | silesia.tar |
| lz4hc 1.11.0 -12  |   13.9 MB/s |   4665 MB/s | 36.45 | silesia.tar |
| zxc 1.0.0 -3      |    219 MB/s |   5383 MB/s | 46.57 | silesia.tar |
| zxc 1.0.0 -7      |   8.15 MB/s |   3385 MB/s | 33.09 | silesia.tar |
| lzav 7.2 -1       |    521 MB/s |   3077 MB/s | 39.23 | silesia.tar |
| lzav 7.2 -2       |   62.1 MB/s |   2291 MB/s | 34.54 | silesia.tar |
| snappy 1.3.1      |    556 MB/s |   1427 MB/s | 47.85 | silesia.tar |
| zstd 1.5.7 -1     |    469 MB/s |   1532 MB/s | 34.55 | silesia.tar |
| zstd 1.5.7 -11    |   25.5 MB/s |   1408 MB/s | 27.35 | silesia.tar |
| zstd 1.5.7 -18    |   3.10 MB/s |   1414 MB/s | 25.13 | silesia.tar |
| zstd 1.5.7 -22    |   1.97 MB/s |   1272 MB/s | 24.67 | silesia.tar |
| brotli 1.2.0 -5   |   56.6 MB/s |    530 MB/s | 28.11 | silesia.tar |
| brotli 1.2.0 -8   |   15.8 MB/s |    558 MB/s | 26.96 | silesia.tar |
| brotli 1.2.0 -11  |   0.72 MB/s |    470 MB/s | 23.79 | silesia.tar |
| xz 5.8.4 -6       |   3.50 MB/s |    155 MB/s | 23.35 | silesia.tar |
| xz 5.8.4 -9       |   2.95 MB/s |    149 MB/s | 23.01 | silesia.tar |
| bzip3 1.5.4 -5    |   13.2 MB/s |   12.8 MB/s | 22.30 | silesia.tar |
| bzip2 1.0.8 -9    |   16.1 MB/s |   43.2 MB/s | 25.74 | silesia.tar |

</details>

---

## Game Asset Corpus

There's no standard corpus for this, so I unwrapped the archives of some games (14 games, using 12 different engines), and put together a corpus (totalling 263 MB) containing the following data types: textures (33 %), geometry (15 %), levels (14 %), engine packages (13 %), other raster data (10 %), text and tables (9 %) and animation (6 %).

Games usually compress data in small independent blocks, so results are given for the whole file, and for 256 KiB and 64 KiB blocks. The block results use lzbench's `-b` option (`-b256`, `-b64`), which cuts the tar into fixed-size blocks and compresses and decompresses each block independently.

### Intel

These results are from the same Intel x86-64 setup described previously.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="lzbench-results-archive/0.9.0/decode_vs_ratio_game_dark.svg">
  <img alt="Decode throughput vs compression ratio on a game asset corpus (Intel), whole file and in 256 KiB and 64 KiB blocks" src="lzbench-results-archive/0.9.0/decode_vs_ratio_game_light.svg">
</picture>

#### Whole file

| Compressor name     | Compression | Decompress. | Compr. size | Ratio |
| ------------------- | ----------- | ----------- | ----------- | ----- |
| misa77 0.9.0 -1     |    330 MB/s |   4255 MB/s |   150705323 | 57.24 |
| misa77 0.9.0 -2     |    225 MB/s |   4865 MB/s |   145767581 | 55.36 |
| **misa77 0.9.0 -3** | **85.5 MB/s** | **5700 MB/s** | **141725840** | **53.83** |
| misa77 0.9.0 -4     |   37.0 MB/s |   4501 MB/s |   135244018 | 51.36 |
| misa77 0.9.0 -5     |   10.9 MB/s |   4567 MB/s |   129910358 | 49.34 |
| misa77 0.9.0 -6     |   1.94 MB/s |   5417 MB/s |   116372402 | 44.20 |
| **misa77ec 0.9.0 -11** | **34.0 MB/s** | **2218 MB/s** | **96343225** | **36.59** |
| **misa77ec 0.9.0 -12** | **6.92 MB/s** | **2179 MB/s** | **90918083** | **34.53** |
| **misa77ec 0.9.0 -13** | **1.68 MB/s** | **2279 MB/s** | **86023726** | **32.67** |
| lz4 1.11.0          |    534 MB/s |   2980 MB/s |   142823813 | 54.24 |
| lz4hc 1.11.0 -9     |   23.6 MB/s |   2746 MB/s |   122165338 | 46.40 |
| lz4hc 1.11.0 -12    |   6.70 MB/s |   2834 MB/s |   121732829 | 46.23 |
| lzav 7.2 -1         |    506 MB/s |   2248 MB/s |   132868680 | 50.46 |
| lzav 7.2 -2         |   93.5 MB/s |   1931 MB/s |   121761787 | 46.24 |
| zxc 1.0.0 -3        |    184 MB/s |   4125 MB/s |   154902064 | 58.83 |
| zxc 1.0.0 -5        |   57.7 MB/s |   3402 MB/s |   132312231 | 50.25 |
| zxc 1.0.0 -7        |   7.25 MB/s |   1724 MB/s |   117229590 | 44.52 |
| zstd 1.5.7 -1       |    360 MB/s |    792 MB/s |   114616340 | 43.53 |
| zstd 1.5.7 -5       |    100 MB/s |    748 MB/s |   104365048 | 39.64 |
| zstd 1.5.7 -11      |   36.0 MB/s |    784 MB/s |   100651951 | 38.23 |
| zstd 1.5.7 -15      |   11.4 MB/s |    791 MB/s |   100226917 | 38.07 |
| zstd 1.5.7 -19      |   3.80 MB/s |    602 MB/s |    91747266 | 34.84 |
| zstd 1.5.7 -22      |   2.39 MB/s |    590 MB/s |    91643641 | 34.81 |
| zlib 1.4 -9         |   4.25 MB/s |    182 MB/s |   106990390 | 40.63 |
| libdeflate 1.26 -12 |   4.18 MB/s |    466 MB/s |   103400315 | 39.27 |
| brotli 1.2.0 -5     |   40.6 MB/s |    200 MB/s |    98941974 | 37.58 |
| brotli 1.2.0 -8     |   9.93 MB/s |    200 MB/s |    97786595 | 37.14 |
| xz 5.8.4 -6         |   3.07 MB/s |   52.8 MB/s |    80487772 | 30.57 |
| xz 5.8.4 -9         |   2.65 MB/s |   52.8 MB/s |    80312924 | 30.50 |
| bzip3 1.5.4 -5      |   8.69 MB/s |   8.92 MB/s |    96093841 | 36.50 |
| bzip2 1.0.8 -9      |   6.96 MB/s |   22.4 MB/s |   101586954 | 38.58 |

#### 256 KiB blocks

| Compressor name     | Compression | Decompress. | Compr. size | Ratio |
| ------------------- | ----------- | ----------- | ----------- | ----- |
| misa77 0.9.0 -1     |    336 MB/s |   4190 MB/s |   151897710 | 57.69 |
| misa77 0.9.0 -2     |    228 MB/s |   4789 MB/s |   147100669 | 55.87 |
| **misa77 0.9.0 -3** | **85.2 MB/s** | **5602 MB/s** | **143155756** | **54.37** |
| misa77 0.9.0 -4     |   38.5 MB/s |   4403 MB/s |   136732102 | 51.93 |
| misa77 0.9.0 -5     |   9.97 MB/s |   4466 MB/s |   131565676 | 49.97 |
| misa77 0.9.0 -6     |   2.59 MB/s |   5293 MB/s |   121713088 | 46.23 |
| **misa77ec 0.9.0 -11** | **24.0 MB/s** | **2081 MB/s** | **102573732** | **38.96** |
| **misa77ec 0.9.0 -12** | **3.65 MB/s** | **2052 MB/s** | **95994848** | **36.46** |
| **misa77ec 0.9.0 -13** | **1.57 MB/s** | **2188 MB/s** | **91218292** | **34.64** |
| lz4 1.11.0          |    540 MB/s |   2982 MB/s |   143456810 | 54.48 |
| lz4hc 1.11.0 -9     |   25.2 MB/s |   2738 MB/s |   123672012 | 46.97 |
| lz4hc 1.11.0 -12    |   7.28 MB/s |   2828 MB/s |   123260887 | 46.81 |
| lzav 7.2 -1         |    492 MB/s |   2275 MB/s |   138471611 | 52.59 |
| lzav 7.2 -2         |    110 MB/s |   1938 MB/s |   129111210 | 49.04 |
| zxc 1.0.0 -3        |    187 MB/s |   3302 MB/s |   153199994 | 58.18 |
| zxc 1.0.0 -5        |   59.6 MB/s |   2728 MB/s |   132924513 | 50.48 |
| zxc 1.0.0 -7        |   7.31 MB/s |   1463 MB/s |   117520179 | 44.63 |
| zstd 1.5.7 -1       |    343 MB/s |    761 MB/s |   115076662 | 43.71 |
| zstd 1.5.7 -5       |   94.3 MB/s |    745 MB/s |   108931410 | 41.37 |
| zstd 1.5.7 -11      |   19.8 MB/s |    753 MB/s |   103735709 | 39.40 |
| zstd 1.5.7 -15      |   7.79 MB/s |    576 MB/s |    97587093 | 37.06 |
| zstd 1.5.7 -19      |   3.76 MB/s |    554 MB/s |    96663587 | 36.71 |
| zstd 1.5.7 -22      |   2.99 MB/s |    553 MB/s |    96651131 | 36.71 |
| zlib 1.4 -9         |   4.45 MB/s |    181 MB/s |   107525194 | 40.84 |
| libdeflate 1.26 -12 |   4.13 MB/s |    459 MB/s |   104033438 | 39.51 |
| brotli 1.2.0 -5     |   38.3 MB/s |    191 MB/s |   100099465 | 38.02 |
| brotli 1.2.0 -8     |   23.3 MB/s |    190 MB/s |    99516558 | 37.80 |
| xz 5.8.4 -6         |   3.78 MB/s |   49.5 MB/s |    85225544 | 32.37 |
| xz 5.8.4 -9         |   2.43 MB/s |   48.4 MB/s |    85225544 | 32.37 |
| bzip3 1.5.4 -5      |   8.64 MB/s |   9.56 MB/s |    94522128 | 35.90 |
| bzip2 1.0.8 -9      |   8.38 MB/s |   23.6 MB/s |   102207006 | 38.82 |

#### 64 KiB blocks

| Compressor name     | Compression | Decompress. | Compr. size | Ratio |
| ------------------- | ----------- | ----------- | ----------- | ----- |
| misa77 0.9.0 -1     |    343 MB/s |   4112 MB/s |   155591506 | 59.09 |
| misa77 0.9.0 -2     |    229 MB/s |   4650 MB/s |   151249040 | 57.44 |
| **misa77 0.9.0 -3** | **83.8 MB/s** | **5398 MB/s** | **147471320** | **56.01** |
| misa77 0.9.0 -4     |   37.5 MB/s |   4191 MB/s |   141329601 | 53.68 |
| misa77 0.9.0 -5     |   12.1 MB/s |   4257 MB/s |   136723427 | 51.93 |
| misa77 0.9.0 -6     |   2.77 MB/s |   5065 MB/s |   126321138 | 47.98 |
| **misa77ec 0.9.0 -11** | **33.3 MB/s** | **1878 MB/s** | **107097433** | **40.67** |
| **misa77ec 0.9.0 -12** | **3.78 MB/s** | **1882 MB/s** | **101424823** | **38.52** |
| **misa77ec 0.9.0 -13** | **1.85 MB/s** | **2028 MB/s** | **96372610** | **36.60** |
| lz4 1.11.0          |    442 MB/s |   2297 MB/s |   143943797 | 54.67 |
| lz4hc 1.11.0 -9     |   31.5 MB/s |   2721 MB/s |   128308752 | 48.73 |
| lz4hc 1.11.0 -12    |   9.83 MB/s |   2811 MB/s |   127965091 | 48.60 |
| lzav 7.2 -1         |    460 MB/s |   1933 MB/s |   140685930 | 53.43 |
| lzav 7.2 -2         |    120 MB/s |   1982 MB/s |   135399817 | 51.42 |
| zxc 1.0.0 -3        |    227 MB/s |   3145 MB/s |   153341815 | 58.24 |
| zxc 1.0.0 -5        |   77.5 MB/s |   2624 MB/s |   137049655 | 52.05 |
| zxc 1.0.0 -7        |   7.80 MB/s |   1186 MB/s |   121146254 | 46.01 |
| zstd 1.5.7 -1       |    349 MB/s |    730 MB/s |   117956147 | 44.80 |
| zstd 1.5.7 -5       |   97.0 MB/s |    651 MB/s |   109918280 | 41.75 |
| zstd 1.5.7 -11      |   23.0 MB/s |    707 MB/s |   107866597 | 40.97 |
| zstd 1.5.7 -15      |   9.25 MB/s |    574 MB/s |   102728810 | 39.02 |
| zstd 1.5.7 -19      |   3.42 MB/s |    552 MB/s |   101658046 | 38.61 |
| zstd 1.5.7 -22      |   2.53 MB/s |    552 MB/s |   101633314 | 38.60 |
| zlib 1.4 -9         |   5.13 MB/s |    176 MB/s |   109015280 | 41.40 |
| libdeflate 1.26 -12 |   4.28 MB/s |    440 MB/s |   105794683 | 40.18 |
| brotli 1.2.0 -5     |   37.9 MB/s |    180 MB/s |   103342038 | 39.25 |
| brotli 1.2.0 -8     |   24.9 MB/s |    177 MB/s |   102947903 | 39.10 |
| xz 5.8.4 -6         |   3.83 MB/s |   47.0 MB/s |    90293872 | 34.29 |
| xz 5.8.4 -9         |   1.53 MB/s |   45.8 MB/s |    90293872 | 34.29 |
| bzip3 1.5.4 -5      |   8.42 MB/s |   9.11 MB/s |    98976550 | 37.59 |
| bzip2 1.0.8 -9      |   8.24 MB/s |   23.6 MB/s |   106170403 | 40.32 |


### Apple M4 Pro (ARM)

These results are from the same ARM setup described previously.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="lzbench-results-archive/0.9.0/m4pro_decode_vs_ratio_game_dark.svg">
  <img alt="Decode throughput vs compression ratio on a game asset corpus (Apple M4 Pro), whole file and in 256 KiB and 64 KiB blocks" src="lzbench-results-archive/0.9.0/m4pro_decode_vs_ratio_game_light.svg">
</picture>

#### Whole file

| Compressor name     | Compression | Decompress. | Compr. size | Ratio |
| ------------------- | ----------- | ----------- | ----------- | ----- |
| misa77 0.9.0 -1     |    818 MB/s |  12398 MB/s |   150705323 | 57.24 |
| misa77 0.9.0 -2     |    575 MB/s |  14375 MB/s |   145767581 | 55.36 |
| **misa77 0.9.0 -3** | **210 MB/s** | **15992 MB/s** | **141725840** | **53.83** |
| misa77 0.9.0 -4     |   95.4 MB/s |  11827 MB/s |   135244018 | 51.36 |
| misa77 0.9.0 -5     |   24.5 MB/s |  11633 MB/s |   129910358 | 49.34 |
| misa77 0.9.0 -6     |   4.32 MB/s |  14536 MB/s |   116372402 | 44.20 |
| **misa77ec 0.9.0 -11** | **91.8 MB/s** | **5527 MB/s** | **96343225** | **36.59** |
| **misa77ec 0.9.0 -12** | **18.2 MB/s** | **5450 MB/s** | **90918083** | **34.53** |
| **misa77ec 0.9.0 -13** | **4.06 MB/s** | **5611 MB/s** | **86023726** | **32.67** |
| lz4 1.11.0          |   1363 MB/s |   8004 MB/s |   142823813 | 54.24 |
| lz4hc 1.11.0 -9     |   57.8 MB/s |   6989 MB/s |   122165338 | 46.40 |
| lz4hc 1.11.0 -12    |   16.3 MB/s |   7114 MB/s |   121732829 | 46.23 |
| lzav 7.2 -1         |   1161 MB/s |   6491 MB/s |   132868680 | 50.46 |
| lzav 7.2 -2         |    273 MB/s |   5445 MB/s |   121761787 | 46.24 |
| zxc 1.0.0 -3        |    439 MB/s |  14019 MB/s |   154902064 | 58.83 |
| zxc 1.0.0 -5        |    132 MB/s |  10778 MB/s |   132312231 | 50.25 |
| zxc 1.0.0 -7        |   16.5 MB/s |   5308 MB/s |   117229590 | 44.52 |
| zstd 1.5.7 -1       |    925 MB/s |   1677 MB/s |   114616340 | 43.53 |
| zstd 1.5.7 -5       |    250 MB/s |   1533 MB/s |   104365048 | 39.64 |
| zstd 1.5.7 -11      |   86.1 MB/s |   1622 MB/s |   100651951 | 38.23 |
| zstd 1.5.7 -15      |   23.6 MB/s |   1640 MB/s |   100226917 | 38.07 |
| zstd 1.5.7 -19      |   8.63 MB/s |   1236 MB/s |    91747266 | 34.84 |
| zstd 1.5.7 -22      |   5.45 MB/s |   1218 MB/s |    91643641 | 34.81 |
| zlib 1.4 -9         |   11.0 MB/s |    481 MB/s |   106990390 | 40.63 |
| libdeflate 1.26 -12 |   11.3 MB/s |   1083 MB/s |   103400315 | 39.27 |
| brotli 1.2.0 -5     |    106 MB/s |    475 MB/s |    98941974 | 37.58 |
| brotli 1.2.0 -8     |   26.6 MB/s |    473 MB/s |    97786595 | 37.14 |
| xz 5.8.4 -6         |   7.08 MB/s |    103 MB/s |    80487772 | 30.57 |
| xz 5.8.4 -9         |   5.68 MB/s |    103 MB/s |    80312924 | 30.50 |
| bzip3 1.5.4 -5      |   15.0 MB/s |   22.5 MB/s |    96093841 | 36.50 |
| bzip2 1.0.8 -9      |   17.6 MB/s |   60.1 MB/s |   101586954 | 38.58 |

#### 256 KiB blocks

| Compressor name     | Compression | Decompress. | Compr. size | Ratio |
| ------------------- | ----------- | ----------- | ----------- | ----- |
| misa77 0.9.0 -1     |    829 MB/s |  12141 MB/s |   151897710 | 57.69 |
| misa77 0.9.0 -2     |    582 MB/s |  13987 MB/s |   147100669 | 55.87 |
| **misa77 0.9.0 -3** | **211 MB/s** | **15341 MB/s** | **143155756** | **54.37** |
| misa77 0.9.0 -4     |   93.0 MB/s |  11512 MB/s |   136732102 | 51.93 |
| misa77 0.9.0 -5     |   24.4 MB/s |  11463 MB/s |   131565676 | 49.97 |
| misa77 0.9.0 -6     |   6.48 MB/s |  14487 MB/s |   121713088 | 46.23 |
| **misa77ec 0.9.0 -11** | **87.7 MB/s** | **5451 MB/s** | **102573732** | **38.96** |
| **misa77ec 0.9.0 -12** | **11.4 MB/s** | **5439 MB/s** | **95994848** | **36.46** |
| **misa77ec 0.9.0 -13** | **4.02 MB/s** | **5585 MB/s** | **91218292** | **34.64** |
| lz4 1.11.0          |   1366 MB/s |   8018 MB/s |   143456810 | 54.48 |
| lz4hc 1.11.0 -9     |   62.1 MB/s |   7023 MB/s |   123672012 | 46.97 |
| lz4hc 1.11.0 -12    |   17.8 MB/s |   7095 MB/s |   123260887 | 46.81 |
| lzav 7.2 -1         |   1156 MB/s |   6506 MB/s |   138471611 | 52.59 |
| lzav 7.2 -2         |    317 MB/s |   5476 MB/s |   129111210 | 49.04 |
| zxc 1.0.0 -3        |    445 MB/s |  12021 MB/s |   153199994 | 58.18 |
| zxc 1.0.0 -5        |    137 MB/s |   9503 MB/s |   132924513 | 50.48 |
| zxc 1.0.0 -7        |   16.8 MB/s |   4736 MB/s |   117520179 | 44.63 |
| zstd 1.5.7 -1       |    894 MB/s |   1605 MB/s |   115076662 | 43.71 |
| zstd 1.5.7 -5       |    231 MB/s |   1548 MB/s |   108931410 | 41.37 |
| zstd 1.5.7 -11      |   48.9 MB/s |   1534 MB/s |   103735709 | 39.40 |
| zstd 1.5.7 -15      |   19.6 MB/s |   1189 MB/s |    97587093 | 37.06 |
| zstd 1.5.7 -19      |   10.2 MB/s |   1136 MB/s |    96663587 | 36.71 |
| zstd 1.5.7 -22      |   8.46 MB/s |   1138 MB/s |    96651131 | 36.71 |
| zlib 1.4 -9         |   11.3 MB/s |    479 MB/s |   107525194 | 40.84 |
| libdeflate 1.26 -12 |   11.1 MB/s |   1074 MB/s |   104033438 | 39.51 |
| brotli 1.2.0 -5     |   93.0 MB/s |    440 MB/s |   100099465 | 38.02 |
| brotli 1.2.0 -8     |   55.5 MB/s |    432 MB/s |    99516558 | 37.80 |
| xz 5.8.4 -6         |   10.3 MB/s |   93.8 MB/s |    85225544 | 32.37 |
| xz 5.8.4 -9         |   8.89 MB/s |   93.8 MB/s |    85225544 | 32.37 |
| bzip3 1.5.4 -5      |   14.8 MB/s |   24.2 MB/s |    94522128 | 35.90 |
| bzip2 1.0.8 -9      |   19.9 MB/s |   58.4 MB/s |   102207006 | 38.82 |

#### 64 KiB blocks

| Compressor name     | Compression | Decompress. | Compr. size | Ratio |
| ------------------- | ----------- | ----------- | ----------- | ----- |
| misa77 0.9.0 -1     |    839 MB/s |  11688 MB/s |   155591506 | 59.09 |
| misa77 0.9.0 -2     |    587 MB/s |  13366 MB/s |   151249040 | 57.44 |
| **misa77 0.9.0 -3** | **210 MB/s** | **14472 MB/s** | **147471320** | **56.01** |
| misa77 0.9.0 -4     |   87.8 MB/s |  10857 MB/s |   141329601 | 53.68 |
| misa77 0.9.0 -5     |   27.3 MB/s |  10994 MB/s |   136723427 | 51.93 |
| misa77 0.9.0 -6     |   6.77 MB/s |  14265 MB/s |   126321138 | 47.98 |
| **misa77ec 0.9.0 -11** | **83.1 MB/s** | **5023 MB/s** | **107097433** | **40.67** |
| **misa77ec 0.9.0 -12** | **11.6 MB/s** | **5105 MB/s** | **101424823** | **38.52** |
| **misa77ec 0.9.0 -13** | **4.65 MB/s** | **5253 MB/s** | **96372610** | **36.60** |
| lz4 1.11.0          |   1097 MB/s |   5934 MB/s |   143943797 | 54.67 |
| lz4hc 1.11.0 -9     |   82.9 MB/s |   7060 MB/s |   128308752 | 48.73 |
| lz4hc 1.11.0 -12    |   24.9 MB/s |   7102 MB/s |   127965091 | 48.60 |
| lzav 7.2 -1         |   1041 MB/s |   5467 MB/s |   140685930 | 53.43 |
| lzav 7.2 -2         |    336 MB/s |   5599 MB/s |   135399817 | 51.42 |
| zxc 1.0.0 -3        |    554 MB/s |  11347 MB/s |   153341815 | 58.24 |
| zxc 1.0.0 -5        |    189 MB/s |   9015 MB/s |   137049655 | 52.05 |
| zxc 1.0.0 -7        |   18.8 MB/s |   3828 MB/s |   121146254 | 46.01 |
| zstd 1.5.7 -1       |    897 MB/s |   1555 MB/s |   117956147 | 44.80 |
| zstd 1.5.7 -5       |    251 MB/s |   1327 MB/s |   109918280 | 41.75 |
| zstd 1.5.7 -11      |   57.7 MB/s |   1458 MB/s |   107866597 | 40.97 |
| zstd 1.5.7 -15      |   24.1 MB/s |   1198 MB/s |   102728810 | 39.02 |
| zstd 1.5.7 -19      |   9.68 MB/s |   1147 MB/s |   101658046 | 38.61 |
| zstd 1.5.7 -22      |   7.35 MB/s |   1147 MB/s |   101633314 | 38.60 |
| zlib 1.4 -9         |   12.8 MB/s |    467 MB/s |   109015280 | 41.40 |
| libdeflate 1.26 -12 |   11.7 MB/s |   1027 MB/s |   105794683 | 40.18 |
| brotli 1.2.0 -5     |   96.5 MB/s |    422 MB/s |   103342038 | 39.25 |
| brotli 1.2.0 -8     |   48.2 MB/s |    413 MB/s |   102947903 | 39.10 |
| xz 5.8.4 -6         |   10.5 MB/s |   89.4 MB/s |    90293872 | 34.29 |
| xz 5.8.4 -9         |   7.88 MB/s |   85.4 MB/s |    90293872 | 34.29 |
| bzip3 1.5.4 -5      |   14.7 MB/s |   23.0 MB/s |    98976550 | 37.59 |
| bzip2 1.0.8 -9      |   19.5 MB/s |   59.4 MB/s |   106170403 | 40.32 |