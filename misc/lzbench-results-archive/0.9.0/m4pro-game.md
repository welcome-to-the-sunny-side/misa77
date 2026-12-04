# Game asset corpus, Apple M4 Pro

lzbench, single thread, Apple M4 Pro (macOS 15.3.1, Clang 16, on mains power). Ratio is the compressed size as a percentage of the original.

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
| misa77 0.9.0 -1         |   818 MB/s | 12398 MB/s |   150705323 | 57.24 |
| misa77 0.9.0 -2         |   575 MB/s | 14375 MB/s |   145767581 | 55.36 |
| misa77 0.9.0 -3         |   210 MB/s | 15992 MB/s |   141725840 | 53.83 |
| misa77 0.9.0 -4         |  95.4 MB/s | 11827 MB/s |   135244018 | 51.36 |
| misa77 0.9.0 -5         |  24.5 MB/s | 11633 MB/s |   129910358 | 49.34 |
| misa77 0.9.0 -6         |  4.32 MB/s | 14536 MB/s |   116372402 | 44.20 |
| misa77ec 0.9.0 -11      |  91.8 MB/s |  5527 MB/s |    96343225 | 36.59 |
| misa77ec 0.9.0 -12      |  18.2 MB/s |  5450 MB/s |    90918083 | 34.53 |
| misa77ec 0.9.0 -13      |  4.06 MB/s |  5611 MB/s |    86023726 | 32.67 |
| lz4 1.11.0              |  1363 MB/s |  8004 MB/s |   142823813 | 54.24 |
| lz4hc 1.11.0 -9         |  57.8 MB/s |  6989 MB/s |   122165338 | 46.40 |
| lz4hc 1.11.0 -12        |  16.3 MB/s |  7114 MB/s |   121732829 | 46.23 |
| lzav 7.2 -1             |  1161 MB/s |  6491 MB/s |   132868680 | 50.46 |
| lzav 7.2 -2             |   273 MB/s |  5445 MB/s |   121761787 | 46.24 |
| zxc 1.0.0 -3            |   439 MB/s | 14019 MB/s |   154902064 | 58.83 |
| zxc 1.0.0 -5            |   132 MB/s | 10778 MB/s |   132312231 | 50.25 |
| zxc 1.0.0 -7            |  16.5 MB/s |  5308 MB/s |   117229590 | 44.52 |
| zstd 1.5.7 -1           |   925 MB/s |  1677 MB/s |   114616340 | 43.53 |
| zstd 1.5.7 -5           |   250 MB/s |  1533 MB/s |   104365048 | 39.64 |
| zstd 1.5.7 -11          |  86.1 MB/s |  1622 MB/s |   100651951 | 38.23 |
| zstd 1.5.7 -15          |  23.6 MB/s |  1640 MB/s |   100226917 | 38.07 |
| zstd 1.5.7 -19          |  8.63 MB/s |  1236 MB/s |    91747266 | 34.84 |
| zstd 1.5.7 -22          |  5.45 MB/s |  1218 MB/s |    91643641 | 34.81 |
| zlib 1.4 -9             |  11.0 MB/s |   481 MB/s |   106990390 | 40.63 |
| libdeflate 1.26 -12     |  11.3 MB/s |  1083 MB/s |   103400315 | 39.27 |
| brotli 1.2.0 -5         |   106 MB/s |   475 MB/s |    98941974 | 37.58 |
| brotli 1.2.0 -8         |  26.6 MB/s |   473 MB/s |    97786595 | 37.14 |
| xz 5.8.4 -6             |  7.08 MB/s |   103 MB/s |    80487772 | 30.57 |
| xz 5.8.4 -9             |  5.68 MB/s |   103 MB/s |    80312924 | 30.50 |
| bzip3 1.5.4 -5          |  15.0 MB/s |  22.5 MB/s |    96093841 | 36.50 |
| bzip2 1.0.8 -9          |  17.6 MB/s |  60.1 MB/s |   101586954 | 38.58 |

## 256 KiB blocks (`-b256`)

| Compressor name         | Compression| Decompress.| Compr. size | Ratio |
| ---------------         | -----------| -----------| ----------- | ----- |
| misa77 0.9.0 -1         |   829 MB/s | 12141 MB/s |   151897710 | 57.69 |
| misa77 0.9.0 -2         |   582 MB/s | 13987 MB/s |   147100669 | 55.87 |
| misa77 0.9.0 -3         |   211 MB/s | 15341 MB/s |   143155756 | 54.37 |
| misa77 0.9.0 -4         |  93.0 MB/s | 11512 MB/s |   136732102 | 51.93 |
| misa77 0.9.0 -5         |  24.4 MB/s | 11463 MB/s |   131565676 | 49.97 |
| misa77 0.9.0 -6         |  6.48 MB/s | 14487 MB/s |   121713088 | 46.23 |
| misa77ec 0.9.0 -11      |  87.7 MB/s |  5451 MB/s |   102573732 | 38.96 |
| misa77ec 0.9.0 -12      |  11.4 MB/s |  5439 MB/s |    95994848 | 36.46 |
| misa77ec 0.9.0 -13      |  4.02 MB/s |  5585 MB/s |    91218292 | 34.64 |
| lz4 1.11.0              |  1366 MB/s |  8018 MB/s |   143456810 | 54.48 |
| lz4hc 1.11.0 -9         |  62.1 MB/s |  7023 MB/s |   123672012 | 46.97 |
| lz4hc 1.11.0 -12        |  17.8 MB/s |  7095 MB/s |   123260887 | 46.81 |
| lzav 7.2 -1             |  1156 MB/s |  6506 MB/s |   138471611 | 52.59 |
| lzav 7.2 -2             |   317 MB/s |  5476 MB/s |   129111210 | 49.04 |
| zxc 1.0.0 -3            |   445 MB/s | 12021 MB/s |   153199994 | 58.18 |
| zxc 1.0.0 -5            |   137 MB/s |  9503 MB/s |   132924513 | 50.48 |
| zxc 1.0.0 -7            |  16.8 MB/s |  4736 MB/s |   117520179 | 44.63 |
| zstd 1.5.7 -1           |   894 MB/s |  1605 MB/s |   115076662 | 43.71 |
| zstd 1.5.7 -5           |   231 MB/s |  1548 MB/s |   108931410 | 41.37 |
| zstd 1.5.7 -11          |  48.9 MB/s |  1534 MB/s |   103735709 | 39.40 |
| zstd 1.5.7 -15          |  19.6 MB/s |  1189 MB/s |    97587093 | 37.06 |
| zstd 1.5.7 -19          |  10.2 MB/s |  1136 MB/s |    96663587 | 36.71 |
| zstd 1.5.7 -22          |  8.46 MB/s |  1138 MB/s |    96651131 | 36.71 |
| zlib 1.4 -9             |  11.3 MB/s |   479 MB/s |   107525194 | 40.84 |
| libdeflate 1.26 -12     |  11.1 MB/s |  1074 MB/s |   104033438 | 39.51 |
| brotli 1.2.0 -5         |  93.0 MB/s |   440 MB/s |   100099465 | 38.02 |
| brotli 1.2.0 -8         |  55.5 MB/s |   432 MB/s |    99516558 | 37.80 |
| xz 5.8.4 -6             |  10.3 MB/s |  93.8 MB/s |    85225544 | 32.37 |
| xz 5.8.4 -9             |  8.89 MB/s |  93.8 MB/s |    85225544 | 32.37 |
| bzip3 1.5.4 -5          |  14.8 MB/s |  24.2 MB/s |    94522128 | 35.90 |
| bzip2 1.0.8 -9          |  19.9 MB/s |  58.4 MB/s |   102207006 | 38.82 |

## 64 KiB blocks (`-b64`)

| Compressor name         | Compression| Decompress.| Compr. size | Ratio |
| ---------------         | -----------| -----------| ----------- | ----- |
| misa77 0.9.0 -1         |   839 MB/s | 11688 MB/s |   155591506 | 59.09 |
| misa77 0.9.0 -2         |   587 MB/s | 13366 MB/s |   151249040 | 57.44 |
| misa77 0.9.0 -3         |   210 MB/s | 14472 MB/s |   147471320 | 56.01 |
| misa77 0.9.0 -4         |  87.8 MB/s | 10857 MB/s |   141329601 | 53.68 |
| misa77 0.9.0 -5         |  27.3 MB/s | 10994 MB/s |   136723427 | 51.93 |
| misa77 0.9.0 -6         |  6.77 MB/s | 14265 MB/s |   126321138 | 47.98 |
| misa77ec 0.9.0 -11      |  83.1 MB/s |  5023 MB/s |   107097433 | 40.67 |
| misa77ec 0.9.0 -12      |  11.6 MB/s |  5105 MB/s |   101424823 | 38.52 |
| misa77ec 0.9.0 -13      |  4.65 MB/s |  5253 MB/s |    96372610 | 36.60 |
| lz4 1.11.0              |  1097 MB/s |  5934 MB/s |   143943797 | 54.67 |
| lz4hc 1.11.0 -9         |  82.9 MB/s |  7060 MB/s |   128308752 | 48.73 |
| lz4hc 1.11.0 -12        |  24.9 MB/s |  7102 MB/s |   127965091 | 48.60 |
| lzav 7.2 -1             |  1041 MB/s |  5467 MB/s |   140685930 | 53.43 |
| lzav 7.2 -2             |   336 MB/s |  5599 MB/s |   135399817 | 51.42 |
| zxc 1.0.0 -3            |   554 MB/s | 11347 MB/s |   153341815 | 58.24 |
| zxc 1.0.0 -5            |   189 MB/s |  9015 MB/s |   137049655 | 52.05 |
| zxc 1.0.0 -7            |  18.8 MB/s |  3828 MB/s |   121146254 | 46.01 |
| zstd 1.5.7 -1           |   897 MB/s |  1555 MB/s |   117956147 | 44.80 |
| zstd 1.5.7 -5           |   251 MB/s |  1327 MB/s |   109918280 | 41.75 |
| zstd 1.5.7 -11          |  57.7 MB/s |  1458 MB/s |   107866597 | 40.97 |
| zstd 1.5.7 -15          |  24.1 MB/s |  1198 MB/s |   102728810 | 39.02 |
| zstd 1.5.7 -19          |  9.68 MB/s |  1147 MB/s |   101658046 | 38.61 |
| zstd 1.5.7 -22          |  7.35 MB/s |  1147 MB/s |   101633314 | 38.60 |
| zlib 1.4 -9             |  12.8 MB/s |   467 MB/s |   109015280 | 41.40 |
| libdeflate 1.26 -12     |  11.7 MB/s |  1027 MB/s |   105794683 | 40.18 |
| brotli 1.2.0 -5         |  96.5 MB/s |   422 MB/s |   103342038 | 39.25 |
| brotli 1.2.0 -8         |  48.2 MB/s |   413 MB/s |   102947903 | 39.10 |
| xz 5.8.4 -6             |  10.5 MB/s |  89.4 MB/s |    90293872 | 34.29 |
| xz 5.8.4 -9             |  7.88 MB/s |  85.4 MB/s |    90293872 | 34.29 |
| bzip3 1.5.4 -5          |  14.7 MB/s |  23.0 MB/s |    98976550 | 37.59 |
| bzip2 1.0.8 -9          |  19.5 MB/s |  59.4 MB/s |   106170403 | 40.32 |
