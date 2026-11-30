# Game asset corpus, Intel

lzbench, single thread, Intel i7-14650HX (P-core, turbo off). Ratio is the compressed size as a percentage of the original.

The corpus is one 263,301,120-byte tar of shipped game data as an engine sees it after unwrapping the game's own archive containers: block-compressed and uncompressed textures, mesh and animation buffers, compiled levels, cooked engine packages, and text, localisation, bytecode and table data. It is drawn from fourteen PC games on twelve engines. Its composition was fixed by data type, engine and game before any file was selected, without knowledge of how any compressor performs on it. It is built from commercial games, so it can't be distributed.

| Data type | Share of bytes |
| --- | --- |
| Block-compressed textures | 32.5 % |
| Geometry | 15.2 % |
| Levels, worlds, scenes | 13.9 % |
| Engine packages, serialized objects | 13.0 % |
| Other raster data | 9.9 % |
| Text, localisation, tables, bytecode | 9.4 % |
| Animation | 6.1 % |

The block tables use lzbench's `-b` option: the tar is cut into fixed-size blocks, and each block is compressed and decompressed independently.

## Whole file

| Compressor name         | Compression| Decompress.| Compr. size | Ratio |
| ---------------         | -----------| -----------| ----------- | ----- |
| misa77 0.9.0 -1         |   330 MB/s |  4255 MB/s |   150705323 | 57.24 |
| misa77 0.9.0 -2         |   225 MB/s |  4865 MB/s |   145767581 | 55.36 |
| misa77 0.9.0 -3         |  85.5 MB/s |  5700 MB/s |   141725840 | 53.83 |
| misa77 0.9.0 -4         |  37.0 MB/s |  4501 MB/s |   135244018 | 51.36 |
| misa77 0.9.0 -5         |  10.9 MB/s |  4567 MB/s |   129910358 | 49.34 |
| misa77 0.9.0 -6         |  1.94 MB/s |  5417 MB/s |   116372402 | 44.20 |
| misa77ec 0.9.0 -11      |  34.0 MB/s |  2218 MB/s |    96343225 | 36.59 |
| misa77ec 0.9.0 -12      |  6.92 MB/s |  2179 MB/s |    90918083 | 34.53 |
| misa77ec 0.9.0 -13      |  1.68 MB/s |  2279 MB/s |    86023726 | 32.67 |
| lz4 1.11.0              |   534 MB/s |  2980 MB/s |   142823813 | 54.24 |
| lz4hc 1.11.0 -9         |  23.6 MB/s |  2746 MB/s |   122165338 | 46.40 |
| lz4hc 1.11.0 -12        |  6.70 MB/s |  2834 MB/s |   121732829 | 46.23 |
| lzav 7.2 -1             |   506 MB/s |  2248 MB/s |   132868680 | 50.46 |
| lzav 7.2 -2             |  93.5 MB/s |  1931 MB/s |   121761787 | 46.24 |
| zxc 1.0.0 -3            |   184 MB/s |  4125 MB/s |   154902064 | 58.83 |
| zxc 1.0.0 -5            |  57.7 MB/s |  3402 MB/s |   132312231 | 50.25 |
| zxc 1.0.0 -7            |  7.25 MB/s |  1724 MB/s |   117229590 | 44.52 |
| zstd 1.5.7 -1           |   360 MB/s |   792 MB/s |   114616340 | 43.53 |
| zstd 1.5.7 -5           |   100 MB/s |   748 MB/s |   104365048 | 39.64 |
| zstd 1.5.7 -11          |  36.0 MB/s |   784 MB/s |   100651951 | 38.23 |
| zstd 1.5.7 -15          |  11.4 MB/s |   791 MB/s |   100226917 | 38.07 |
| zstd 1.5.7 -19          |  3.80 MB/s |   602 MB/s |    91747266 | 34.84 |
| zstd 1.5.7 -22          |  2.39 MB/s |   590 MB/s |    91643641 | 34.81 |
| zlib 1.4 -9             |  4.25 MB/s |   182 MB/s |   106990390 | 40.63 |
| libdeflate 1.26 -12     |  4.18 MB/s |   466 MB/s |   103400315 | 39.27 |
| brotli 1.2.0 -5         |  40.6 MB/s |   200 MB/s |    98941974 | 37.58 |
| brotli 1.2.0 -8         |  9.93 MB/s |   200 MB/s |    97786595 | 37.14 |
| xz 5.8.4 -6             |  3.07 MB/s |  52.8 MB/s |    80487772 | 30.57 |
| xz 5.8.4 -9             |  2.65 MB/s |  52.8 MB/s |    80312924 | 30.50 |
| bzip3 1.5.4 -5          |  8.69 MB/s |  8.92 MB/s |    96093841 | 36.50 |
| bzip2 1.0.8 -9          |  6.96 MB/s |  22.4 MB/s |   101586954 | 38.58 |

## 256 KiB blocks (`-b256`)

| Compressor name         | Compression| Decompress.| Compr. size | Ratio |
| ---------------         | -----------| -----------| ----------- | ----- |
| misa77 0.9.0 -1         |   336 MB/s |  4190 MB/s |   151897710 | 57.69 |
| misa77 0.9.0 -2         |   228 MB/s |  4789 MB/s |   147100669 | 55.87 |
| misa77 0.9.0 -3         |  85.2 MB/s |  5602 MB/s |   143155756 | 54.37 |
| misa77 0.9.0 -4         |  38.5 MB/s |  4403 MB/s |   136732102 | 51.93 |
| misa77 0.9.0 -5         |  9.97 MB/s |  4466 MB/s |   131565676 | 49.97 |
| misa77 0.9.0 -6         |  2.59 MB/s |  5293 MB/s |   121713088 | 46.23 |
| misa77ec 0.9.0 -11      |  24.0 MB/s |  2081 MB/s |   102573732 | 38.96 |
| misa77ec 0.9.0 -12      |  3.65 MB/s |  2052 MB/s |    95994848 | 36.46 |
| misa77ec 0.9.0 -13      |  1.57 MB/s |  2188 MB/s |    91218292 | 34.64 |
| lz4 1.11.0              |   540 MB/s |  2982 MB/s |   143456810 | 54.48 |
| lz4hc 1.11.0 -9         |  25.2 MB/s |  2738 MB/s |   123672012 | 46.97 |
| lz4hc 1.11.0 -12        |  7.28 MB/s |  2828 MB/s |   123260887 | 46.81 |
| lzav 7.2 -1             |   492 MB/s |  2275 MB/s |   138471611 | 52.59 |
| lzav 7.2 -2             |   110 MB/s |  1938 MB/s |   129111210 | 49.04 |
| zxc 1.0.0 -3            |   187 MB/s |  3302 MB/s |   153199994 | 58.18 |
| zxc 1.0.0 -5            |  59.6 MB/s |  2728 MB/s |   132924513 | 50.48 |
| zxc 1.0.0 -7            |  7.31 MB/s |  1463 MB/s |   117520179 | 44.63 |
| zstd 1.5.7 -1           |   343 MB/s |   761 MB/s |   115076662 | 43.71 |
| zstd 1.5.7 -5           |  94.3 MB/s |   745 MB/s |   108931410 | 41.37 |
| zstd 1.5.7 -11          |  19.8 MB/s |   753 MB/s |   103735709 | 39.40 |
| zstd 1.5.7 -15          |  7.79 MB/s |   576 MB/s |    97587093 | 37.06 |
| zstd 1.5.7 -19          |  3.76 MB/s |   554 MB/s |    96663587 | 36.71 |
| zstd 1.5.7 -22          |  2.99 MB/s |   553 MB/s |    96651131 | 36.71 |
| zlib 1.4 -9             |  4.45 MB/s |   181 MB/s |   107525194 | 40.84 |
| libdeflate 1.26 -12     |  4.13 MB/s |   459 MB/s |   104033438 | 39.51 |
| brotli 1.2.0 -5         |  38.3 MB/s |   191 MB/s |   100099465 | 38.02 |
| brotli 1.2.0 -8         |  23.3 MB/s |   190 MB/s |    99516558 | 37.80 |
| xz 5.8.4 -6             |  3.78 MB/s |  49.5 MB/s |    85225544 | 32.37 |
| xz 5.8.4 -9             |  2.43 MB/s |  48.4 MB/s |    85225544 | 32.37 |
| bzip3 1.5.4 -5          |  8.64 MB/s |  9.56 MB/s |    94522128 | 35.90 |
| bzip2 1.0.8 -9          |  8.38 MB/s |  23.6 MB/s |   102207006 | 38.82 |

## 64 KiB blocks (`-b64`)

| Compressor name         | Compression| Decompress.| Compr. size | Ratio |
| ---------------         | -----------| -----------| ----------- | ----- |
| misa77 0.9.0 -1         |   343 MB/s |  4112 MB/s |   155591506 | 59.09 |
| misa77 0.9.0 -2         |   229 MB/s |  4650 MB/s |   151249040 | 57.44 |
| misa77 0.9.0 -3         |  83.8 MB/s |  5398 MB/s |   147471320 | 56.01 |
| misa77 0.9.0 -4         |  37.5 MB/s |  4191 MB/s |   141329601 | 53.68 |
| misa77 0.9.0 -5         |  12.1 MB/s |  4257 MB/s |   136723427 | 51.93 |
| misa77 0.9.0 -6         |  2.77 MB/s |  5065 MB/s |   126321138 | 47.98 |
| misa77ec 0.9.0 -11      |  33.3 MB/s |  1878 MB/s |   107097433 | 40.67 |
| misa77ec 0.9.0 -12      |  3.78 MB/s |  1882 MB/s |   101424823 | 38.52 |
| misa77ec 0.9.0 -13      |  1.85 MB/s |  2028 MB/s |    96372610 | 36.60 |
| lz4 1.11.0              |   442 MB/s |  2297 MB/s |   143943797 | 54.67 |
| lz4hc 1.11.0 -9         |  31.5 MB/s |  2721 MB/s |   128308752 | 48.73 |
| lz4hc 1.11.0 -12        |  9.83 MB/s |  2811 MB/s |   127965091 | 48.60 |
| lzav 7.2 -1             |   460 MB/s |  1933 MB/s |   140685930 | 53.43 |
| lzav 7.2 -2             |   120 MB/s |  1982 MB/s |   135399817 | 51.42 |
| zxc 1.0.0 -3            |   227 MB/s |  3145 MB/s |   153341815 | 58.24 |
| zxc 1.0.0 -5            |  77.5 MB/s |  2624 MB/s |   137049655 | 52.05 |
| zxc 1.0.0 -7            |  7.80 MB/s |  1186 MB/s |   121146254 | 46.01 |
| zstd 1.5.7 -1           |   349 MB/s |   730 MB/s |   117956147 | 44.80 |
| zstd 1.5.7 -5           |  97.0 MB/s |   651 MB/s |   109918280 | 41.75 |
| zstd 1.5.7 -11          |  23.0 MB/s |   707 MB/s |   107866597 | 40.97 |
| zstd 1.5.7 -15          |  9.25 MB/s |   574 MB/s |   102728810 | 39.02 |
| zstd 1.5.7 -19          |  3.42 MB/s |   552 MB/s |   101658046 | 38.61 |
| zstd 1.5.7 -22          |  2.53 MB/s |   552 MB/s |   101633314 | 38.60 |
| zlib 1.4 -9             |  5.13 MB/s |   176 MB/s |   109015280 | 41.40 |
| libdeflate 1.26 -12     |  4.28 MB/s |   440 MB/s |   105794683 | 40.18 |
| brotli 1.2.0 -5         |  37.9 MB/s |   180 MB/s |   103342038 | 39.25 |
| brotli 1.2.0 -8         |  24.9 MB/s |   177 MB/s |   102947903 | 39.10 |
| xz 5.8.4 -6             |  3.83 MB/s |  47.0 MB/s |    90293872 | 34.29 |
| xz 5.8.4 -9             |  1.53 MB/s |  45.8 MB/s |    90293872 | 34.29 |
| bzip3 1.5.4 -5          |  8.42 MB/s |  9.11 MB/s |    98976550 | 37.59 |
| bzip2 1.0.8 -9          |  8.24 MB/s |  23.6 MB/s |   106170403 | 40.32 |
