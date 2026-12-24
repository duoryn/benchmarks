#!/usr/bin/env python3
"""Compare Duoryn with C, C++, Rust and Zig on Linux, and a small server also with nginx.

python3 -B run.py PART...     prints tables and writes target/results.json

speed     eight small programs on one processor
areas     28 kinds of everyday work, Duoryn against Rust
work      work of a typical service: JSON, sorting, counting, hashing, compression
build     from a small change to a finished program, and the size of the program
server    requests per second and latency of the same small JSON service
memory    memory and start of that service, also with 1,000 waiting clients
mistakes  fifteen typical mistakes, and what becomes of them

DUORYN, RUSTC, CARGO and ZIG can name other tools. A compiler that is missing leaves
its column out in the part speed.
"""
from concurrent.futures import ThreadPoolExecutor
import hashlib
import http.client
import json
import os
from pathlib import Path
import platform
import random
import resource
import shutil
import signal
import socket
import statistics
import subprocess
import sys
import time

HERE = Path(__file__).resolve().parent
OUT = HERE / "target"
WORKERS = 4
CPUS = sorted(os.sched_getaffinity(0))
ENV = dict(os.environ)
SEARCH = "/search?q=hello"


def tool(variable, name):
    return os.environ.get(variable) or shutil.which(name) or shutil.which(name, path=Path.home() / ".cargo/bin")


DUO = str(Path(os.environ.get("DUORYN", HERE.parent / "duoryn/duoryn")).resolve())
RUSTC, CARGO, ZIG = tool("RUSTC", "rustc"), tool("CARGO", "cargo"), tool("ZIG", "zig")
COMPILERS = {
    "Duoryn": (".duo", [DUO, "build"]),
    "C": (".c", ["gcc", "-O2"]),
    "C++": (".cpp", ["g++", "-std=c++23", "-O2"]),
    "Rust": (".rs", [RUSTC, "--edition=2024", "-C", "opt-level=3"]),
    "Zig": (".zig", [ZIG, "build-exe", "-O", "ReleaseFast", "-mcpu=baseline"]),
    # Duoryn always checks positions and overflow, so these two are the closer match.
    "Rust, checked": (".rs", [RUSTC, "--edition=2024", "-C", "opt-level=3", "-C", "overflow-checks=on"]),
    "Zig, checked": (".zig", [ZIG, "build-exe", "-O", "ReleaseSafe", "-mcpu=baseline"]),
}
MODES = {"Zig": "ReleaseFast", "Zig, checked": "ReleaseSafe"}
LIBRARIES = {"server": ["-I/usr/include/jsoncpp", "-ldrogon", "-ltrantor", "-ljsoncpp"], "work": ["-lcrypto", "-lz"]}


def label(language):
    return language.replace(", ", "-").replace(" ", "-").replace("++", "pp").lower()


def call(command, **options):
    return subprocess.run([str(part) for part in command], env=ENV, capture_output=True, text=True, errors="replace", **options)


def compiled(language, source, output, flags=(), libraries=()):
    """Build one file. The answer is the finished compiler run, or None without the tool or the file."""
    suffix, command = COMPILERS[language]
    if not command[0] or not source.with_suffix(suffix).is_file():
        return None
    output.unlink(missing_ok=True)
    target = [f"-femit-bin={output}", "--cache-dir", OUT / "zig-cache"] if suffix == ".zig" else ["-o", output]
    return call([*command, *flags, *target, source.with_suffix(suffix), *(["-lm"] if language == "C" else libraries)])


def finished(done):
    if done is None or done.returncode:
        raise SystemExit(done.stderr + done.stdout if done else "A compiler is missing")


def cargo(folder, *arguments):
    finished(call([CARGO, *arguments, "--quiet", "--manifest-path", folder / "Cargo.toml"]))


def zig(folder, step, mode, output=OUT / "zig"):
    """Build one step of the Zig project. The programs land in output/bin."""
    finished(call([ZIG, "build", step, f"-Doptimize={mode}", "-Dcpu=baseline", "--prefix", output, "--cache-dir", OUT / "zig-cache"], cwd=folder))


def pin():
    os.sched_setaffinity(0, CPUS[:1])


def timed(command):
    start = time.perf_counter()
    text = subprocess.run(command, check=True, capture_output=True, text=True, preexec_fn=pin).stdout
    return (time.perf_counter() - start) * 1000, text


def peak(command):
    """Peak memory in MiB, read every millisecond because it is gone after the end."""
    child, most = subprocess.Popen(command, stdout=subprocess.DEVNULL), 0
    while child.poll() is None:
        try:
            status = Path(f"/proc/{child.pid}/status").read_text()
            most = max(most, int(status.split("VmHWM:")[1].split()[0]) / 1024)
        except (IndexError, OSError):
            pass
        time.sleep(0.001)
    return round(most, 1)


def show(title, rows):
    """Print a table. rows is {row: {column: value}}."""
    columns = list(dict.fromkeys(column for row in rows.values() for column in row))
    lines = [[title, *columns], *([name, *(str(row.get(column, "-")) for column in columns)] for name, row in rows.items())]
    widths = [max(len(line[i]) for line in lines) for i in range(len(lines[0]))]
    print("\n" + "\n".join("  ".join(cell.rjust(width) if i else cell.ljust(width) for i, (cell, width) in enumerate(zip(line, widths))) for line in lines), flush=True)


def speed():
    names = ["fib", "sieve", "collatz", "mandel", "trees", "nbody", "spectral", "fannkuch"]

    def program(name, language):
        output = OUT / f"{name}-{label(language)}"
        done = compiled(language, HERE / "speed" / name, output)
        if done and done.returncode:
            print(f"{language} does not build {name}: {(done.stderr or done.stdout).strip().splitlines()[0]}", file=sys.stderr)
        return str(output) if done and done.returncode == 0 else None

    with ThreadPoolExecutor(len(CPUS)) as pool:
        built = {name: {language: pool.submit(program, name, language) for language in COMPILERS} for name in names}
    result = {}
    for name in names:
        programs = {language: found.result() for language, found in built[name].items() if found.result()}
        times, answers = {language: [] for language in programs}, set()
        for _ in range(9):
            for language in random.sample(list(programs), len(programs)):
                elapsed, answer = timed([programs[language]])
                times[language].append(elapsed)
                answers.add(answer)
        if len(answers) != 1:
            raise SystemExit(f"{name}: the programs disagree: {answers}")
        result[name] = {language: {"ms": round(statistics.median(times[language]), 1)} for language in programs}
        if name in ("sieve", "trees"):  # the others hardly use memory
            for language in programs:
                result[name][language]["peak_mib"] = peak([programs[language]])
    show("milliseconds", {name: {language: value["ms"] for language, value in row.items()} for name, row in result.items()})
    show("peak MiB", {name: {language: value["peak_mib"] for language, value in row.items()} for name, row in result.items() if "peak_mib" in row["Duoryn"]})
    means = {language: round(statistics.geometric_mean(row["Duoryn"]["ms"] / row[language]["ms"] for row in result.values() if language in row), 2) for language in COMPILERS if language in result["fib"]}
    show("Duoryn's time compared with", {"geometric mean": means})
    return {"programs": result, "duoryn_compared_with": means}


# What stands behind the names in areas.duo and areas.rs
AREAS = {
    "calls": "a function that calls itself", "matrix": "product of two matrices, lists in a list", "particles": "a list of records, changed in place",
    "vectors": "small records that functions return", "grow": "a list of two million numbers", "middle": "insert and remove in the middle of a list",
    "life": "a grid with its neighbours", "int-map": "counting numbers in a map", "text-map": "counting words in a map",
    "building": "a text of 900,000 parts", "searching": "searching in a long text", "read-table": "lines and columns of a table",
    "replacing": "replacing in a long text", "letters": "upper and lower case", "numbers": "decimal numbers to text and back",
    "sort-texts": "sorting 100,000 texts", "sort-records": "sorting 100,000 records by a number", "grouping": "sums for each name",
    "pipeline": "filter, map and sum", "calculate": "taking a formula apart and working it out", "trees": "trees of enum values",
    "bytes": "a million single bytes", "paths": "shortest way with a heap of records", "finding": "finding a text in a list",
    "characters": "characters of a text with accents", "files": "writing a file and reading its lines", "options": "a function that returns an Option",
    "walking": "going through a map in its order",
}


def areas():
    """Each program measures its areas itself and prints a sum for each, which has to be the same."""
    programs = {"Duoryn": OUT / "areas-duoryn", "Rust": OUT / "areas-rust"}
    for language, output in programs.items():
        finished(compiled(language, HERE / "speed/areas", output, ["-C", "codegen-units=1"] if language == "Rust" else []))
    times, sums = {}, {}
    for _ in range(9):
        for language in random.sample(list(programs), 2):
            for line in timed([programs[language]])[1].splitlines():
                name, milliseconds, found = line.split()
                times.setdefault(name, {}).setdefault(language, []).append(float(milliseconds))
                sums.setdefault(name, set()).add(found)
    if any(len(found) != 1 for found in sums.values()):
        raise SystemExit(f"the programs disagree: {sums}")
    result = {}
    for name, row in times.items():
        middle = {language: statistics.median(row[language]) for language in programs}
        result[AREAS[name]] = {**{language: round(value, 2) for language, value in middle.items()}, "times": round(middle["Duoryn"] / middle["Rust"], 2)}
    show("milliseconds", result)
    mean = round(statistics.geometric_mean(row["times"] for row in result.values()), 2)
    print(f"Duoryn takes {mean} times as long as Rust, geometric mean")
    return {"areas": result, "duoryn_compared_with_rust": mean}


def services(name):
    """Build a service in every language that has one. The answer is {language: program}."""
    programs = {language: OUT / f"{name}-{label(language)}" for language in ("Duoryn", "C++", "Rust", *MODES)}
    finished(compiled("Duoryn", HERE / f"services/{name}", programs["Duoryn"]))
    finished(compiled("C++", HERE / f"services/{name}", programs["C++"], libraries=LIBRARIES[name]))
    cargo(HERE / "services/rust", "build", "--release", "--target-dir", OUT / "cargo")
    shutil.copy(OUT / f"cargo/release/{name}", programs["Rust"])
    for language, mode in MODES.items():
        zig(HERE / "services/zig", name, mode)
        shutil.copy(OUT / f"zig/bin/{name}", programs[language])
    return programs


def work():
    programs, times, answers = services("work"), {}, {}
    for _ in range(7):
        for language in random.sample(list(programs), len(programs)):
            for line in timed([programs[language]])[1].splitlines():
                task, micros, answer = line.split()
                times.setdefault(task, {}).setdefault(language, []).append(int(micros))
                answers.setdefault(task, {})[language] = int(answer)
    for task, found in answers.items():
        if task != "gzip" and len(set(found.values())) != 1:
            raise SystemExit(f"{task}: the programs disagree: {found}")
    result = {task: {language: round(statistics.median(row[language]) / 1000, 2) for language in programs} for task, row in times.items()}
    show("milliseconds", result)
    memory = {language: peak([program]) for language, program in programs.items()}
    show("whole program", {"peak MiB": memory, "gzip bytes": answers["gzip"]})
    return {"milliseconds": result, "peak_mib": memory, "gzip_bytes": answers["gzip"]}


def build():
    """Change one text in the service, then check or build it again."""
    folder = OUT / "change"
    shutil.rmtree(folder, ignore_errors=True)
    shutil.copytree(HERE / "services", folder)
    sources = {"Duoryn": folder / "server.duo", "C++": folder / "server.cpp", "Rust": folder / "rust/src/server.rs", "Zig": folder / "zig/src/server.zig"}
    plain = {"CARGO_PROFILE_RELEASE_LTO": "false", "CARGO_PROFILE_RELEASE_CODEGEN_UNITS": "16"}
    target = ["--bin", "server", "--target-dir", OUT / "change-cargo"]
    steps = {
        "Duoryn: check": ("Duoryn", lambda: call([DUO, "check", sources["Duoryn"]])),
        "Duoryn: finished program": ("Duoryn", lambda: compiled("Duoryn", folder / "server", OUT / "changed-duoryn")),
        "C++: check": ("C++", lambda: compiled("C++", folder / "server", OUT / "changed-cpp", ["-fsyntax-only"], LIBRARIES["server"])),
        "C++: program for tests": ("C++", lambda: compiled("C++", folder / "server", OUT / "changed-cpp", ["-O0"], LIBRARIES["server"])),
        "C++: finished program": ("C++", lambda: compiled("C++", folder / "server", OUT / "changed-cpp", (), LIBRARIES["server"])),
        "Rust: check": ("Rust", lambda: cargo(folder / "rust", "check", *target)),
        "Rust: program for tests": ("Rust", lambda: cargo(folder / "rust", "build", *target)),
        "Rust: finished program": ("Rust", lambda: cargo(folder / "rust", "build", "--release", *target)),
        "Rust: finished program, LTO": ("Rust", lambda: cargo(folder / "rust", "build", "--release", *target[:3], OUT / "change-cargo-lto")),
        "Zig: check": ("Zig", lambda: zig(folder / "zig", "check", "Debug")),
        "Zig: program for tests": ("Zig", lambda: zig(folder / "zig", "server", "Debug")),
        "Zig: finished program": ("Zig", lambda: zig(folder / "zig", "server", "ReleaseFast")),
        "Zig: finished program, checked": ("Zig", lambda: zig(folder / "zig", "server", "ReleaseSafe")),
    }
    result = {}
    for name, (language, step) in steps.items():
        ENV.update({} if name.endswith("LTO") else plain)
        if name.endswith("LTO"):
            for variable in plain:
                ENV.pop(variable, None)
        step()
        times = []
        for number in range(7 if name.startswith(("Duoryn", "Rust: check")) else 3):
            text = sources[language].read_text()
            sources[language].write_text(text.replace('"main', f'"main{number}', 1) if number == 0 else text.replace(f'"main{number - 1}', f'"main{number}', 1))
            start = time.perf_counter()
            done = step()
            times.append((time.perf_counter() - start) * 1000)
            if done and done.returncode:
                raise SystemExit(f"{name}: {done.stdout}{done.stderr}")
        sources[language].write_text(text.replace(f'"main{number - 1}', '"main', 1))
        result[name] = {"ms": round(statistics.median(times))}
    show("after a small change", result)
    for variable in plain:  # The service itself uses the options in Cargo.toml.
        ENV.pop(variable, None)
    sizes = {language: {"bytes": size(path), "with shared libraries": size(path) + shared(path)} for language, path in services("server").items()}
    show("size of the server", sizes)
    return {"after_a_change": result, "size": sizes}


def size(program):
    """Bytes without the names and debug information that some compilers add."""
    copy = OUT / "stripped"
    shutil.copy(program, copy)
    call(["strip", copy])
    return copy.stat().st_size


def shared(program):
    """Bytes of the shared libraries that a program loads."""
    paths = (word for line in call(["ldd", program]).stdout.splitlines() for word in line.split())
    return sum(path.stat().st_size for path in {Path(word).resolve() for word in paths if word.startswith("/")})


def servers():
    """Commands that start the service on a port with WORKERS processes or threads."""
    programs = services("server")
    commands = {language: lambda port, path=path: [path, port, WORKERS] for language, path in programs.items()}
    if shutil.which("nginx"):
        commands["nginx"] = nginx
    return commands


def nginx(port):
    """The answer stands in the configuration, so this shows the cost of HTTP alone in C."""
    folder = OUT / "nginx"
    folder.mkdir(exist_ok=True)
    answer = '{"service":"search","q":"$arg_q","hits":5,"index":"main"}'
    paths = " ".join(f"{kind}_temp_path {folder};" for kind in ("client_body", "proxy", "fastcgi", "uwsgi", "scgi"))
    (folder / "nginx.conf").write_text(f"""daemon off; pid {folder}/pid; error_log stderr crit; worker_processes {WORKERS};
events {{ worker_connections 4096; }}
http {{ access_log off; {paths} keepalive_requests 1000000000; server {{ listen 127.0.0.1:{port} reuseport;
  location = /search {{ default_type application/json; add_header x-service search; return 200 '{answer}'; }} }} }}
""")
    return ["nginx", "-e", "stderr", "-p", folder, "-c", folder / "nginx.conf"]


def ask(port, path=SEARCH):
    connection = http.client.HTTPConnection("127.0.0.1", port, timeout=5)
    connection.request("GET", path)
    answer = connection.getresponse()
    body = json.loads(answer.read())
    connection.close()
    return answer.status, answer.headers["content-type"].split(";")[0], answer.headers["x-service"], body


def started(command, port, prefix=()):
    """Start a server in its own process group. The answer is the process and the time to the first answer."""
    start = time.perf_counter()
    child = subprocess.Popen([str(part) for part in [*prefix, *command]], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, start_new_session=True)
    while time.perf_counter() - start < 20:
        try:
            answer = ask(port)
        except (OSError, http.client.HTTPException):
            time.sleep(0.0005)
            continue
        if answer != (200, "application/json", "search", {"service": "search", "q": "hello", "hits": 5, "index": "main"}):
            raise SystemExit(f"wrong answer: {answer}")
        return child, (time.perf_counter() - start) * 1000
    raise SystemExit(f"no server on port {port}: {command}")


def stop(child):
    os.killpg(child.pid, signal.SIGTERM)
    try:
        child.wait(10)
    except subprocess.TimeoutExpired:
        os.killpg(child.pid, signal.SIGKILL)
        child.wait()


def server():
    if "--inside" not in sys.argv:
        # Own network, so that a million short connections cannot fill the tables of the machine.
        os.execvp("unshare", ["unshare", "--net", "--map-current-user", "--keep-caps", sys.executable, "-B", __file__, "--inside", "server"])
    subprocess.run(["ip", "link", "set", "lo", "up"], check=True)
    generator = OUT / "load"
    subprocess.run(["gcc", "-O2", "-pthread", "-o", generator, HERE / "load.c"], check=True)
    here, there = (",".join(map(str, cpus)) for cpus in (CPUS[:WORKERS], CPUS[WORKERS:3 * WORKERS]))
    result, commands, port = {}, servers(), 20000
    for mode in ("reuse", "close"):
        samples = {name: [] for name in commands}
        for _ in range(3):
            for name in random.sample(list(commands), len(commands)):
                port += 1
                child, _ = started(commands[name](port), port, ["taskset", "-c", here])
                line = subprocess.run(["taskset", "-c", there, generator, str(port), "8", "64", "4", mode, SEARCH, "2"], check=True, capture_output=True, text=True).stdout
                stop(child)
                samples[name].append(json.loads(line))
        result[mode] = {}
        for name, found in samples.items():
            if any(sample["bad"] for sample in found):
                raise SystemExit(f"{name}: failed requests: {found}")
            result[mode][name] = {key: round(statistics.median(sample[key] for sample in found)) for key in ("rps", "p50", "p99", "p999")}
        show({"reuse": "one connection for all requests", "close": "a new connection for each request"}[mode], result[mode])
    return result


def memory():
    result, commands, port = {}, servers(), 21000 + os.getpid() % 997
    for name, command in commands.items():
        starts = []
        for _ in range(7):
            port += 1
            child, elapsed = started(command(port), port)
            starts.append(elapsed)
            stop(child)
        port += 1
        unit = f"languages-{os.getpid()}-{port}"
        child, _ = started(command(port), port, ["systemd-run", "--user", "--scope", "--quiet", "--unit", unit])
        group = Path("/sys/fs/cgroup" + Path(f"/proc/{child.pid}/cgroup").read_text().split("::")[1].strip())
        if unit not in str(group):
            raise SystemExit(f"{name} runs in {group}")

        def used():
            """Memory of the processes and of the kernel for them, without cached files."""
            fields = dict(line.split() for line in (group / "memory.stat").read_text().splitlines())
            return round(sum(int(fields.get(key, 0)) for key in ("anon", "shmem", "kernel", "sock")) / 1048576, 2)

        def cpu():
            return int((group / "cpu.stat").read_text().split()[1]) / 1000

        connection = http.client.HTTPConnection("127.0.0.1", port, timeout=10)
        for _ in range(15000):
            try:
                connection.request("GET", SEARCH)
                connection.getresponse().read()
            except (OSError, http.client.HTTPException):
                connection.close()
        connection.close()
        time.sleep(0.5)
        row = {"start ms": round(statistics.median(starts), 1), "MiB after 15,000 requests": used()}
        clients = []
        for _ in range(1000):
            client = socket.create_connection(("127.0.0.1", port))
            client.sendall(f"GET {SEARCH} HTTP/1.1\r\nHost: localhost\r\n\r\n".encode())
            clients.append(client)
        for client in clients:
            client.recv(4096)
        row["MiB with 1,000 waiting clients"] = used()
        for client in clients:
            client.close()
        time.sleep(4)
        before = cpu()
        time.sleep(6)
        row["CPU ms in 6 idle seconds"] = round(cpu() - before, 1)
        result[name] = row
        stop(child)
    show(f"service with {WORKERS} workers", result)
    return result


# Title, arguments and the right output, if the program should print anything at all.
MISTAKES = {
    "position": ("a position outside of a list", ["3"], None),
    "overflow": ("a sum too large for 64 bits", ["9223372036854775807"], "9223372036854775808"),
    "narrow": ("300 stored in a byte", ["300"], "300"),
    "freed": ("memory used after it was given back", ["Ada", "Eve"], "Ada"),
    "missing": ("the name of a user that does not exist", ["2"], None),
    "state": ("a new state that one place forgets", [], "sent"),
    "field": ("a new field that one place forgets", [], None),
    "failure": ("a failed operation that nobody looks at", [], None),
    "copy": ("a change to a copy", [], "10"),
    "threads": ("two threads that change one number", [], "20000000"),
    "access": ("a helper that quietly reads a file", [], None),
    "endless": ("a function that calls itself forever", [], None),
    "hidden": ("a second variable that hides the first", ["-"], "new guest\nHello guest"),
    "compare": ("a comparison in place of an assignment", ["off"], "0"),
    "forgotten": ("a result that is calculated and never used", [], "25"),
}


def fate(language, name, arguments, right):
    """What becomes of a mistake: not possible, not built, stops with a message, crash without one, right or wrong."""
    output = OUT / f"mistake-{name}-{label(language)}"
    warnings = ["-Wall", "-Wextra", "-Wno-unused-parameter"] if language in ("C", "C++") else []
    done = compiled("Zig, checked" if language == "Zig" else language, HERE / "mistakes" / name, output, warnings)
    if done is None:
        return "not possible"
    if done.returncode:
        return "not built"
    child = call([output, *arguments], timeout=60, cwd=OUT)
    if child.returncode:
        result = "stops" if child.stderr.strip() else "crash"
    else:
        result = "right" if (child.stdout or child.stderr).strip() == right else "wrong"
    # The warning about the file in "access" is about something else.
    return result + ", warning" if name != "access" and "warning" in done.stderr else result


def mistakes():
    languages = ("Duoryn", "C", "C++", "Rust", "Zig")
    with ThreadPoolExecutor(len(CPUS)) as pool:
        fates = {name: {language: pool.submit(fate, language, name, *MISTAKES[name][1:]) for language in languages} for name in MISTAKES}
    result = {MISTAKES[name][0]: {language: found.result() for language, found in row.items()} for name, row in fates.items()}
    show("mistake", result)
    return result


def about():
    """The machine and the versions of the tools."""
    model = next(line.split(":")[1].strip() for line in Path("/proc/cpuinfo").read_text().splitlines() if line.startswith("model name"))
    commands = {"Duoryn": [DUO, "--version"], "C": ["gcc", "--version"], "C++": ["g++", "--version"], "Rust": [RUSTC, "--version"],
                "Zig": [ZIG, "version"], "nginx": ["nginx", "-v"]}
    versions = {}
    for name, command in commands.items():
        if command[0] and shutil.which(command[0]):
            done = call(command)
            versions[name] = (done.stdout or done.stderr).splitlines()[0]
    digest = hashlib.sha256(Path(DUO).read_bytes()).hexdigest()
    return {"processor": model, "processors": len(CPUS), "system": platform.platform(), "duoryn_sha256": digest, "versions": versions}


def main():
    # A server with 1,000 clients needs more open files than the 1,024 of a usual shell.
    resource.setrlimit(resource.RLIMIT_NOFILE, (8192, resource.getrlimit(resource.RLIMIT_NOFILE)[1]))
    parts = {"speed": speed, "areas": areas, "work": work, "build": build, "server": server, "memory": memory, "mistakes": mistakes}
    chosen = [part for part in sys.argv[1:] if part != "--inside"]
    if not chosen or any(part not in parts for part in chosen):
        raise SystemExit(__doc__)
    OUT.mkdir(parents=True, exist_ok=True)
    for part in chosen:
        if part == "server" and len(chosen) > 1:
            subprocess.run([sys.executable, "-B", __file__, "server"], check=True)
            continue
        (OUT / f"{part}.json").write_text(json.dumps(parts[part](), indent=1) + "\n")
    found = {part: json.loads((OUT / f"{part}.json").read_text()) for part in parts if (OUT / f"{part}.json").is_file()}
    (OUT / "results.json").write_text(json.dumps({"machine": about(), **found}, indent=1) + "\n")


if __name__ == "__main__":
    main()
