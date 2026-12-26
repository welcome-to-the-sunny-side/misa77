// misa77 - A codec optimized for decompression throughput
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Shreyas Ghildiyal <nonadhocproblems@gmail.com>
//
// misa77 command-line tool.
//
// This CLI was built with the help of the following entities (as I'm too lazy):
// - Claude Opus 4.8
// - Claude Fable 5
//
// Two file-based subcommands over the misa77 library codecs:
//   compress    FILE          -> FILE.misa77
//   decompress  FILE.misa77   -> FILE
// and an in-memory benchmark that writes nothing:
//   bench       FILE
//
// Compressed format: [4 byte magic "MSA7"][1 byte version][1 byte flags][raw compression stream]
// Container version 1 = light-format payload, 3 = heavy-format payload, 4 = entropy-format payload
// (see docs/cli-format.md).

#include <algorithm>
#include <cerrno>
#include <charconv>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <filesystem>
#include <iostream>
#include <memory>
#include <misa77/misa77.h>
#include <new>
#include <string>
#include <string_view>
#include <sys/mman.h>
#include <sys/stat.h>
#include <system_error>
#include <unistd.h>

namespace
{
    namespace fs = std::filesystem;

    constexpr std::string_view VERSION_STR = MISA77_VERSION_STR;

    constexpr char MAGIC[4] = {'M', 'S', 'A', '7'};
    // The container version is the compatibility boundary: v1 wraps a light-format
    // payload (readable by every misa build), v3 wraps a heavy-format payload
    // (0.7.0+), v4 wraps an entropy-format payload (0.8.0+). v2 was the heavy format of
    // 0.4.0-0.6.0, which no longer exists.
    // A build rejects versions it does not know, so older tools fail gracefully
    // on newer files instead of feeding an unknown stream to their decoder.
    constexpr uint8_t VERSION_LIGHT = 1;
    constexpr uint8_t VERSION_HEAVY = 3;
    constexpr uint8_t VERSION_ENTROPY = 4;
    constexpr size_t HEADER_SIZE = 6; // 4 magic + 1 version + 1 flags

    [[noreturn]] void die(const std::string& msg)
    {
        std::cerr << "misa: error: " << msg << '\n';
        std::exit(1);
    }

    // ---- --verbose reporting ----

    using clk = std::chrono::steady_clock;

    double seconds_since(clk::time_point t0)
    {
        return std::chrono::duration<double>(clk::now() - t0).count();
    }

    std::string with_commas(uint64_t v)
    {
        std::string s = std::to_string(v);
        for (int i = int(s.size()) - 3; i > 0; i -= 3)
            s.insert(size_t(i), ",");
        return s;
    }

    std::string fixed(double v, int prec)
    {
        char buf[64];
        std::snprintf(buf, sizeof buf, "%.*f", prec, v);
        return buf;
    }

    // "misa: IN -> OUT" + sizes/ratio + codec/total timing. `speed_bytes` is the side the
    // MB/s convention rates: input for compression, output for decompression. The codec
    // line is separate from `total_s` because the wall is typically I/O-dominated.
    void report(const std::string& in_path,
                const std::string& out_path,
                uint64_t in_bytes,
                uint64_t out_bytes,
                uint64_t speed_bytes,
                double codec_s,
                double total_s)
    {
        const double ratio =
            double(std::max(in_bytes, out_bytes)) / double(std::max<uint64_t>(std::min(in_bytes, out_bytes), 1));
        const double mbps = double(speed_bytes) / 1e6 / std::max(codec_s, 1e-9);
        std::cerr << "misa: " << in_path << " -> " << out_path << '\n'
                  << "misa: " << with_commas(in_bytes) << " -> " << with_commas(out_bytes) << " bytes (ratio "
                  << fixed(ratio, 3) << ")\n"
                  << "misa: codec " << fixed(codec_s, 3) << " s (" << fixed(mbps, 1) << " MB/s), total "
                  << fixed(total_s, 2) << " s\n";
    }

    // A memory-mapped file, with two uses:
    //   Mapping in(path):  map an existing file read-only
    //   Mapping out(path, bytes):  create `path` sized to `bytes`, mapped read-write
    // When the final length is only known after writing (compression), call `finish(n)` to shrink
    // the file to `n`.
    class Mapping
    {
    public:
        explicit Mapping(const std::string& path) : path_(path)
        {
            fd_ = open(path.c_str(), O_RDONLY | O_CLOEXEC);
            if (fd_ < 0)
                die("cannot open '" + path + "': " + std::strerror(errno));
            struct stat st{};
            if (fstat(fd_, &st) != 0)
                die("cannot stat '" + path + "': " + std::strerror(errno));
            size_ = static_cast<uint64_t>(st.st_size);
            map(PROT_READ, MAP_PRIVATE);
        }

        Mapping(const std::string& path, uint64_t bytes) : path_(path), size_(bytes)
        {
            fd_ = open(path.c_str(), O_RDWR | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
            if (fd_ < 0)
                die("cannot create '" + path + "': " + std::strerror(errno));
            if (ftruncate(fd_, static_cast<off_t>(size_)) != 0)
                die("cannot size '" + path + "': " + std::strerror(errno));
            map(PROT_READ | PROT_WRITE, MAP_SHARED);
        }

        ~Mapping()
        {
            if (base_ != MAP_FAILED)
                munmap(base_, size_);
            if (fd_ >= 0)
                close(fd_);
        }

        Mapping(const Mapping&) = delete;
        Mapping& operator=(const Mapping&) = delete;

        // Unmap and shrink the file to its real length `n` (<= the reserved size). Call once,
        // after writing, on a writable mapping whose final size wasn't known up front.
        void finish(uint64_t n)
        {
            if (base_ != MAP_FAILED)
            {
                munmap(base_, size_);
                base_ = MAP_FAILED;
            }
            if (ftruncate(fd_, static_cast<off_t>(n)) != 0)
                die("cannot resize '" + path_ + "': " + std::strerror(errno));
            size_ = n;
        }

        uint8_t* data()
        {
            return base_ == MAP_FAILED ? nullptr : static_cast<uint8_t*>(base_);
        }
        const uint8_t* data() const
        {
            return base_ == MAP_FAILED ? nullptr : static_cast<const uint8_t*>(base_);
        }
        uint64_t size() const
        {
            return size_;
        }

    private:
        void map(int prot, int flags)
        {
            if (size_ == 0)
                return; // mmap rejects a zero length; leave the mapping empty (data() == nullptr)
            base_ = mmap(nullptr, size_, prot, flags, fd_, 0);
            if (base_ == MAP_FAILED)
                die("cannot map '" + path_ + "': " + std::strerror(errno));
        }

        std::string path_;
        int fd_ = -1;
        void* base_ = MAP_FAILED;
        uint64_t size_ = 0;
    };

    bool prompt_overwrite(const std::string& path)
    {
        std::cerr << "misa: '" << path << "' exists; overwrite? [y/N] ";
        std::string line;
        if (!std::getline(std::cin, line))
            return false;
        return line == "y" || line == "Y" || line == "yes";
    }

    void ensure_overwritable(const std::string& path, bool force)
    {
        if (fs::exists(path) && !force && !prompt_overwrite(path))
            die("not overwriting '" + path + "'");
    }

    // Refuse to write output onto the very file we are reading: creating the output truncates
    // it, which would destroy the input mid-operation. (Only reachable via an explicit -o; the
    // derived default names never collide with the input.)
    void reject_self_overwrite(const std::string& input, const std::string& output)
    {
        std::error_code ec;
        if (fs::exists(output) && fs::equivalent(input, output, ec) && !ec)
            die("input and output are the same file ('" + output + "')");
    }

    // ---- codec actions ----

    // Returns the final output-file size; `codec_s` gets the library-call time alone.
    uint64_t compress_to(
        const uint8_t* in, uint64_t n, const std::string& outpath, bool force, misa77::config cfg, double& codec_s)
    {
        ensure_overwritable(outpath, force);
        const uint64_t cap = HEADER_SIZE + misa77::compress_bound(n, cfg);
        Mapping out(outpath, cap); // reserve the worst case, shrink to fit below

        uint8_t* buf = out.data();
        std::memcpy(buf, MAGIC, 4);
        buf[4] = cfg.level >= misa77::config::min_elz_level  ? VERSION_ENTROPY
                 : cfg.level == misa77::config::max_lz_level ? VERSION_HEAVY
                                                             : VERSION_LIGHT;
        buf[5] = 0;

        const auto t0 = clk::now();
        const uint64_t csz = misa77::compress(in, n, buf + HEADER_SIZE, cap - HEADER_SIZE, cfg);
        codec_s = seconds_since(t0);
        if (csz == 0)
        {
            unlink(outpath.c_str());
            die("compression failed");
        }
        out.finish(HEADER_SIZE + csz);
        return HEADER_SIZE + csz;
    }

    // Returns the decompressed size; `codec_s` gets the library-call time alone.
    uint64_t decompress_to(const uint8_t* in, uint64_t n, const std::string& outpath, bool force, double& codec_s)
    {
        if (n < HEADER_SIZE + 8)
            die("input is too small to be a misa77 file");
        if (std::memcmp(in, MAGIC, 4) != 0)
            die("not a misa77 file (bad magic)");
        if (in[4] != VERSION_LIGHT and in[4] != VERSION_HEAVY and in[4] != VERSION_ENTROPY)
            die("unsupported misa77 version " + std::to_string(int(in[4])) + " (this build reads v" +
                std::to_string(int(VERSION_LIGHT)) + ", v" + std::to_string(int(VERSION_HEAVY)) + " and v" +
                std::to_string(int(VERSION_ENTROPY)) + ")");
        if (in[5] != 0)
            die("unsupported misa77 flags: " + std::to_string(int(in[5])));

        const uint8_t* payload = in + HEADER_SIZE;
        const uint64_t payload_size = n - HEADER_SIZE;
        const uint64_t orig = misa77::decompressed_size(payload);

        // Mapping the output at exactly `orig` relies on the decoder writing no padding past the
        // logical end; guard that invariant.
        if (misa77::decompressed_buffer_bound(orig) != orig)
            die("internal error: decode buffer bound is not exact");

        ensure_overwritable(outpath, force);
        Mapping out(outpath, orig); // exact size, no finish() needed
        const auto t0 = clk::now();
        const uint64_t r = misa77::decompress(payload, payload_size, out.data(), orig);
        codec_s = seconds_since(t0);
        if (r != orig)
        {
            unlink(outpath.c_str());
            die("decompression failed (corrupt or truncated stream)");
        }
        return orig;
    }

    // ---- bench ----

    // MB/s with about three significant digits, as lzbench prints it.
    std::string speed(double bytes, double s)
    {
        const double v = bytes / 1e6 / std::max(s, 1e-9);
        return fixed(v, v < 10 ? 2 : v < 100 ? 1 : 0);
    }

    // Benchmarks levels [lo, hi] on `path`, entirely in memory: nothing is written to disk and no
    // file I/O is timed. Compression is timed over ONE pass (the high levels take minutes on a
    // large file); decompression repeats for about `budget_s` seconds and the fastest pass
    // counts. Every level's output is decompressed and compared with the input.
    void bench(const std::string& path, int lo, int hi, double budget_s)
    {
        // read(), not mmap: every input page is resident before the first timed pass
        const int fd = open(path.c_str(), O_RDONLY | O_CLOEXEC);
        if (fd < 0)
            die("cannot open '" + path + "': " + std::strerror(errno));
        struct stat st{};
        if (fstat(fd, &st) != 0)
            die("cannot stat '" + path + "': " + std::strerror(errno));
        const uint64_t n = static_cast<uint64_t>(st.st_size);
        if (n > misa77::max_src_size)
            die("'" + path + "' is too large");

        uint64_t cap = 0;
        for (int l = lo; l <= hi; ++l)
            if (misa77::config::valid_level(l))
                cap = std::max(cap, misa77::compress_bound(n, misa77::config(static_cast<int8_t>(l))));
        const uint64_t dcap = misa77::decompressed_buffer_bound(n);

        // new[] without value-initialisation; the memsets below fault the pages in, so that
        // cost stays out of the timings
        const std::unique_ptr<uint8_t[]> src(new (std::nothrow) uint8_t[n + 1]);
        const std::unique_ptr<uint8_t[]> comp(new (std::nothrow) uint8_t[cap]);
        const std::unique_ptr<uint8_t[]> out(new (std::nothrow) uint8_t[dcap + 1]);
        if (!src || !comp || !out)
            die("not enough memory to benchmark '" + path + "'");
        for (uint64_t got = 0; got < n;)
        {
            const ssize_t r = read(fd, src.get() + got, n - got);
            if (r < 0 && errno == EINTR)
                continue;
            if (r <= 0)
                die("cannot read '" + path + "': " + (r < 0 ? std::strerror(errno) : "short read"));
            got += static_cast<uint64_t>(r);
        }
        close(fd);
        std::memset(comp.get(), 0xA5, cap);
        std::memset(out.get(), 0xA5, dcap + 1);

        const std::string name = fs::path(path).filename().string();
        for (int l = lo; l <= hi; ++l)
        {
            // a range may span the gap between the two groups of levels
            if (!misa77::config::valid_level(l))
                continue;
            const misa77::config cfg(static_cast<int8_t>(l));

            auto t0 = clk::now();
            const uint64_t csz = misa77::compress(src.get(), n, comp.get(), cap, cfg);
            const double comp_s = seconds_since(t0);
            if (csz == 0)
                die("compression failed at level " + std::to_string(l));

            // A pass is `reps` decodes, so that tiny inputs are timed over a measurable span.
            double best = 1e300, spent = 0;
            uint64_t reps = 1;
            bool checked = false;
            for (int passes = 0; passes < 3 || spent < budget_s;)
            {
                t0 = clk::now();
                uint64_t r = 0;
                for (uint64_t k = 0; k < reps; ++k)
                    r = misa77::decompress(comp.get(), csz, out.get(), dcap);
                const double s = seconds_since(t0);
                if (!checked)
                {
                    if (r != n || std::memcmp(out.get(), src.get(), n) != 0)
                        die("round trip failed at level " + std::to_string(l));
                    checked = true;
                }
                spent += s;
                if (s < 0.02 && reps < (uint64_t(1) << 30))
                {
                    reps *= 2; // too short to time: not a pass
                    continue;
                }
                best = std::min(best, s / double(reps));
                ++passes;
            }

            char line[512];
            std::snprintf(line,
                          sizeof line,
                          "%2d#%-14s : %10llu -> %10llu (%6.2f%%), %5s MB/s, %5s MB/s\n",
                          l,
                          name.c_str(),
                          static_cast<unsigned long long>(n),
                          static_cast<unsigned long long>(csz),
                          n ? 100.0 * double(csz) / double(n) : 0.0,
                          speed(double(n), comp_s).c_str(),
                          speed(double(n), best).c_str());
            std::cout << line << std::flush;
        }
    }

    // `misa list FILE`: what a `.misa77` holds, read from its container header and the stream's
    // own header, without decompressing. The format stores no checksum and no dictionary, so
    // those two columns stay empty.
    void list_file(const std::string& path)
    {
        const Mapping in(path);
        const uint8_t* data = in.data();
        if (in.size() < HEADER_SIZE + 8)
            die("'" + path + "' is too short to be a misa77 file");
        if (std::memcmp(data, MAGIC, 4) != 0)
            die("'" + path + "' is not a misa77 file (bad magic)");
        if (data[4] != VERSION_LIGHT and data[4] != VERSION_HEAVY and data[4] != VERSION_ENTROPY)
            die("unsupported misa77 version " + std::to_string(int(data[4])) + " (this build reads v" +
                std::to_string(int(VERSION_LIGHT)) + ", v" + std::to_string(int(VERSION_HEAVY)) + " and v" +
                std::to_string(int(VERSION_ENTROPY)) + ")");

        const uint64_t packed = in.size(), unpacked = misa77::decompressed_size(data + HEADER_SIZE);
        std::printf("%16s %16s %8s %10s %9s   %s\n", "Compressed", "Uncompressed", "Ratio", "Checksum", "Dict ID", "Filename");
        std::printf("%16s %16s %8s %10s %9s   %s\n",
                    with_commas(packed).c_str(), with_commas(unpacked).c_str(),
                    packed ? fixed(double(unpacked) / double(packed), 2).c_str() : "-", "-", "-",
                    fs::path(path).filename().string().c_str());
    }

    // ---- args ----

    int parse_level_int(std::string_view s, std::string_view whole)
    {
        int lvl = 0;
        const auto res = std::from_chars(s.data(), s.data() + s.size(), lvl);
        if (res.ec != std::errc() || res.ptr != s.data() + s.size() || !misa77::config::valid_level(lvl))
            die("invalid --level value '" + std::string(whole) + "' (want an integer in [" +
                std::to_string(int(misa77::config::min_lz_level)) + ", " +
                std::to_string(int(misa77::config::max_lz_level)) + "] or [" +
                std::to_string(int(misa77::config::min_elz_level)) + ", " +
                std::to_string(int(misa77::config::max_elz_level)) + "])");
        return lvl;
    }

    misa77::config parse_level(std::string_view s)
    {
        return misa77::config(static_cast<int8_t>(parse_level_int(s, s)));
    }

    // "N" or "A:B" (bench only). The ':' is searched from index 1 so a leading '-' stays a sign.
    void parse_level_range(std::string_view s, int& lo, int& hi)
    {
        const size_t colon = s.find(':', 1);
        if (colon == std::string_view::npos)
        {
            lo = hi = parse_level_int(s, s);
            return;
        }
        lo = parse_level_int(s.substr(0, colon), s);
        hi = parse_level_int(s.substr(colon + 1), s);
        if (lo > hi)
            die("invalid --level range '" + std::string(s) + "' (want A:B with A <= B)");
    }

    double parse_seconds(std::string_view s)
    {
        char* end = nullptr;
        const std::string z(s);
        const double v = std::strtod(z.c_str(), &end);
        if (z.empty() || *end != '\0' || !(v >= 0) || v > 3600)
            die("invalid --time value '" + z + "' (want seconds in [0, 3600])");
        return v;
    }

    [[noreturn]] void usage(int code)
    {
        std::ostream& os = code == 0 ? std::cout : std::cerr;
        os << "misa77 " << VERSION_STR
           << " : a fast-decompression LZ77-style compressor\n\n"
              "USAGE\n"
              "  misa compress    [OPTIONS] FILE     compress FILE -> FILE.misa77\n"
              "  misa decompress  [OPTIONS] FILE     decompress FILE (a .misa77) -> FILE\n"
              "  misa bench       [OPTIONS] FILE     time FILE in memory (writes nothing)\n"
              "  misa list        FILE               print what a .misa77 file holds (writes nothing)\n"
              "  misa help | misa version\n\n"
              "COMPRESS / DECOMPRESS OPTIONS\n"
              "  -o, --output PATH   output path (default derived from FILE)\n"
              "  -f, --force         overwrite the output without asking\n"
              "  -v, --verbose       report sizes, ratio and timing (to stderr)\n\n"
              "COMPRESS OPTIONS\n"
              "  -l, --level N       compression level, "
           << int(misa77::config::min_lz_level) << ".." << int(misa77::config::max_lz_level) << " or "
           << int(misa77::config::min_elz_level) << ".." << int(misa77::config::max_elz_level) << "        [default "
           << int(misa77::config::default_level)
           << "]\n"
              "                      1..6 = fastest decompression\n"
              "                      1 = fastest compression, 2 = fast compression,\n"
              "                      3 = faster decompression, 4 = better ratio,\n"
              "                      5 = best ratio (slow compression),\n"
              "                      6 = large-window format: wins on big inputs\n"
              "                          (slow compression)\n"
              "                      11..13 = entropy-coded format: much better ratio,\n"
              "                          slower decompression\n"
              "                      11 = fast compression, 12 = better ratio,\n"
              "                      13 = best ratio (slowest compression)\n\n"
              "BENCH OPTIONS\n"
              "  -l, --level N|A:B   one level, or the levels A to B         [default all]\n"
              "  -t, --time SECONDS  decompression time budget per level     [default 3]\n"
              "                      Prints, per level: sizes, compressed size in % of the\n"
              "                      original, compression MB/s (one pass) and decompression\n"
              "                      MB/s (fastest pass). Single-threaded and not pinned: for\n"
              "                      stable numbers, pin it to a core on an idle machine.\n";
        std::exit(code);
    }

    int run(int argc, char** argv)
    {
        if (argc < 2)
            usage(1);

        const std::string_view cmd = argv[1];
        if (cmd == "help" || cmd == "-h" || cmd == "--help")
            usage(0);
        if (cmd == "version" || cmd == "--version")
        {
            std::cout << "misa77 " << VERSION_STR << '\n';
            return 0;
        }

        enum class Cmd
        {
            Compress,
            Decompress,
            Bench,
            List
        } which;
        if (cmd == "compress" || cmd == "c")
            which = Cmd::Compress;
        else if (cmd == "decompress" || cmd == "d" || cmd == "x")
            which = Cmd::Decompress;
        else if (cmd == "bench" || cmd == "b")
            which = Cmd::Bench;
        else if (cmd == "list" || cmd == "l")
            which = Cmd::List;
        else
            die("unknown command '" + std::string(cmd) + "' (try: misa help)");

        std::string input, output;
        bool have_input = false, have_output = false, force = false, verbose = false;
        misa77::config cfg;
        bool have_level = false, have_time = false;
        int bench_lo = misa77::config::min_lz_level, bench_hi = misa77::config::max_elz_level;
        double bench_s = 3;

        for (int i = 2; i < argc; ++i)
        {
            const std::string_view s = argv[i];
            auto next = [&](std::string_view name) -> std::string
            {
                if (i + 1 >= argc)
                    die("missing argument for " + std::string(name));
                return argv[++i];
            };
            if (s == "-o" || s == "--output")
                output = next(s), have_output = true;
            else if (s == "-f" || s == "--force")
                force = true;
            else if (s == "-v" || s == "--verbose")
                verbose = true;
            else if ((s == "--level" || s == "-l") && which == Cmd::Bench)
                parse_level_range(next(s), bench_lo, bench_hi), have_level = true;
            else if (s == "--level" || s == "-l")
                cfg = parse_level(next(s)), have_level = true;
            else if (s == "--time" || s == "-t")
                bench_s = parse_seconds(next(s)), have_time = true;
            else if (!s.empty() && s[0] == '-')
                die("unknown option '" + std::string(s) + "'");
            else if (have_input)
                die("multiple input files given");
            else
                input = std::string(s), have_input = true;
        }

        if (!have_input)
            die("missing input file (try: misa help)");

        // Flags that only mean something on one codec path are errors elsewhere: silently
        // ignoring an option the user typed hides a misunderstanding.
        if (have_level && which == Cmd::Decompress)
            die("--level applies only to 'misa compress' and 'misa bench'");
        if (have_time && which != Cmd::Bench)
            die("--time applies only to 'misa bench'");
        if (which == Cmd::Bench && (have_output || force || verbose))
            die("'misa bench' writes no file: -o, -f and -v do not apply");
        if (which == Cmd::List && (have_output || force || verbose || have_level || have_time))
            die("'misa list' prints a header and writes nothing: -o, -f, -v, --level and --time do not apply");

        if (which == Cmd::Bench)
        {
            bench(input, bench_lo, bench_hi, bench_s);
            return 0;
        }
        if (which == Cmd::List)
        {
            list_file(input);
            return 0;
        }

        const auto t0 = clk::now();
        if (which == Cmd::Compress)
        {
            const Mapping in(input);
            const std::string outpath = have_output ? output : input + ".misa77";
            reject_self_overwrite(input, outpath);
            double codec_s = 0;
            const uint64_t out_bytes = compress_to(in.data(), in.size(), outpath, force, cfg, codec_s);
            if (verbose)
                report(input, outpath, in.size(), out_bytes, in.size(), codec_s, seconds_since(t0));
        }
        else // Decompress
        {
            const Mapping in(input);
            std::string outpath;
            if (have_output)
                outpath = output;
            else if (input.ends_with(".misa77"))
                outpath = input.substr(0, input.size() - 7);
            else
                die("cannot derive an output name from '" + input + "'; use -o");
            reject_self_overwrite(input, outpath);
            double codec_s = 0;
            const uint64_t out_bytes = decompress_to(in.data(), in.size(), outpath, force, codec_s);
            if (verbose)
                report(input, outpath, in.size(), out_bytes, out_bytes, codec_s, seconds_since(t0));
        }
        return 0;
    }

} // namespace

int main(int argc, char** argv)
{
    try
    {
        return run(argc, argv);
    }
    catch (const std::exception& e)
    {
        std::cerr << "misa: error: " << e.what() << '\n';
        return 1;
    }
}
