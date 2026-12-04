The `misa` command-line tool produces compressed `.misa77` containers in a format that constitutes a few headers, followed by the raw compression stream (see [`format.md`](format.md))

## Compressed file (`.misa77`)

A `.misa77` file is a 6-byte container header followed by the raw compression stream:

```text
[4 bytes  magic = "MSA7" (0x4D 0x53 0x41 0x37)]
[1 byte   file format version]
[1 byte   flags]
[raw compression stream ...]
```

- `magic`: identifies the file and lets the tool reject input that is trivially non-misa77. It exists as a cheap check when someone accidentally tries to decompress a non-`.misa77` file with `misa`. In this case, the decompressor reports the error. Otherwise, it proceeds to decode the stream using the library's decompress function, and the same guarantees apply here. The program will terminate, and will not crash/engage in any UB, even in the case of a corrupt stream. However, please note that it doesn't necessarily report stream corruption (so for instance, a corrupted stream that happens to be a valid misa77 stream will be decompressed "undetected"), as there isn't a checksum or anything analogous.
- `version`: it is the container version ID. A build only decodes containers whose version it recognizes (currently `1`, `3` and `4`), anything else is rejected. The version describes the payload's stream format: `1` = light (levels 1..5), `3` = heavy (level 6, 0.7.0 onwards), `4` = entropy (levels 11..13, 0.8.0 onwards). Version `2` was the heavy format of 0.4.0-0.6.0, which 0.7.0 replaced. Current builds reject those files, and older builds reject version `3` and `4` files, instead of misdecoding them. Readers may, but need not, cross-check the container version against the stream's own flags byte.
- `flags`: currently `0`, to be used in the future.