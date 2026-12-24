# Duoryn, C, C++, Rust and Zig

[Charts](https://www.duoryn.com/benchmarks) · [Comparison](https://www.duoryn.com/compare) · [Results](results.json) · [Duoryn compiler](https://github.com/duoryn/duoryn)

The same small programs in five languages that compile to machine code and need no garbage collector. [Duoryn, C, C++, Rust and Zig](https://github.com/duoryn/duoryn/blob/main/docs/comparison.md) shows the results and says which language fits which kind of program. [results.json](results.json) has all numbers of 0.5.0 with the machine and the versions of all tools.

| Part | What it compares |
| --- | --- |
| `mistakes` | Fifteen typical mistakes, and whether a program is not built, stops, crashes or goes on with a wrong result |
| `speed` | Eight small programs on one processor |
| `areas` | 28 kinds of everyday work, Duoryn against Rust: lists, maps, texts, sorting, records, enums, files |
| `work` | JSON, sorting, counting, hashing and compression with the usual library of each language |
| `build` | The time from a small change to a finished program, and its size |
| `server` | Requests per second and latency of the same JSON service, also with nginx |
| `memory` | Memory, start and idle processor time of that service, also with 1,000 waiting clients |

The folder [buffer](buffer/) holds one more program in all five languages. It shows who gives a large buffer back, and nothing about it is measured.

```sh
DUORYN=/path/to/duoryn python3 -B run.py mistakes speed areas work build server memory
```

This takes about 15 minutes and writes to `target/`. It needs Linux, Python 3, GCC 14 or newer, Rust with Cargo, and [Zig 0.17](https://ziglang.org/download/). `ZIG=/path/to/zig` names a compiler that is not in `PATH`. nginx is optional. The part `memory` needs a systemd session of the user. On Ubuntu 26.04 this installs what the C++ programs use:

```sh
sudo apt install g++ libdrogon-dev libjsoncpp-dev libglaze-dev libssl-dev zlib1g-dev
```

## How it measures

- Every program checks or prints its result, and the script stops when two languages disagree.
- `speed`, `areas` and `work` run on the first processor in random order. The tables show medians. Each program of `areas` repeats an area five times and reports the fastest round, and the table shows the median of nine such reports.
- Rust uses `HashMap` in `areas`. Maps of both languages are safe from prepared keys, and those of Duoryn also keep the order of their entries.
- `server` runs in a network of its own, so that a million short connections cannot fill the connection table of the machine. The server has four processors and the [load generator](load.c) the next eight. 64 clients ask again as soon as they have an answer, for four seconds after two seconds of warm-up. Each number is the median of three such runs.
- `memory` adds the data of the processes and the memory of the kernel in their control group. Cached files and the program file do not count.
- All programs run on every x86-64 processor. Nothing is built for the special instructions of one machine.

## How each language is built

- C and C++ use GCC with `-O2`. `mistakes` adds `-Wall -Wextra`.
- Rust uses the options of a release. *Checked* adds `overflow-checks`. The service uses axum, serde_json, sha2 and flate2 with full link-time optimization and one code generation unit. The part `build` also shows Cargo's normal release options.
- Zig uses `ReleaseFast`, which leaves the checks of the language out. *Checked* is `ReleaseSafe`, which keeps them and also uses an allocator that looks for mistakes. The part `mistakes` uses `ReleaseSafe`.
- The C++ service uses Drogon and glaze from Ubuntu, the Zig service [httpz](https://github.com/karlseguin/http.zig). Every server gets four workers. httpz also gets four threads for the handlers, because it was slower with its default of 32. With one worker and three threads it answers about a tenth more requests on open connections, but only half as many with new ones.
