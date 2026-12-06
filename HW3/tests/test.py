import argparse
import os
from pathlib import Path
import random
import shlex
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
RANDOM = random.Random(621)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--sanitize", action="store_true")
    options = parser.parse_args()
    compiler = shlex.split(os.environ.get("CXX", "g++"))
    flags = ["-std=c++20", "-Wall", "-Wextra", "-Werror", "-pedantic"]
    environment = os.environ.copy()
    if options.sanitize:
        flags += ["-g", "-fsanitize=address,undefined",
                  "-fno-omit-frame-pointer"]
        environment.setdefault("ASAN_OPTIONS", "detect_leaks=0")
        environment.setdefault("UBSAN_OPTIONS", "halt_on_error=1")
    checks = 0

    with tempfile.TemporaryDirectory(prefix="cpp-hw3-") as temporary:
        build = Path(temporary)
        executables = {}
        for task in range(1, 6):
            target = build / f"task_{task}"
            subprocess.run(compiler + flags + [
                str(ROOT / f"task_{task}" / "main.cpp"), "-o", str(target)
            ], check=True)
            executables[task] = target

        def check(task, data, expected):
            nonlocal checks
            result = subprocess.run(
                [str(executables[task])], input=data, text=True,
                capture_output=True, timeout=15, env=environment
            )
            actual = result.returncode, result.stdout, result.stderr
            if actual != (0, expected, ""):
                raise AssertionError((task, data, actual, expected))
            checks += 1

        check(1, "add 1 8\nadd 2 11\nlist\nundo\nlist\nundo\nundo\nfoo\nstop\n",
              "error: score out of range\n1:8\n(empty)\n"
              "error: nothing to undo\nerror: nothing to undo\n"
              "error: unknown command\n")
        check(1, "avg\nadd 1 0\nadd 2 10\navg\nadd 3\nadd x 8\n"
              "add 4 -1\nadd 5 5 extra\nundo extra\nlist\nstop\n",
              "error: journal is empty\n5.0\n"
              "error: invalid arguments\nerror: invalid arguments\n"
              "error: score out of range\nerror: invalid arguments\n"
              "error: invalid arguments\n1:0 2:10\n")
        check(2, "put room Ivanov 239\nput room Petrov 113\n"
              "put room Ivanov 239\nprint room\nfind room Petrov\n"
              "eq room 0 2\neq room 0 1\nput course 1 Algebra\n"
              "print course\nquit\n",
              "(Ivanov, 239) (Petrov, 113) (Ivanov, 239)\n"
              "(Petrov, 113)\nequal\nnot equal\n(1, Algebra)\n")
        check(2, "print room\nfind room absent\neq room -1 0\n"
              "put room A 1\nput room A 2\nfind room A\nflip room 0\n"
              "put course 1 Algebra\nflip course 0\neq course 0 0\n"
              "eq course 0 1\nput room B\nput unknown X 5\n"
              "print room extra\nfoo\nquit\n",
              "(empty)\nerror\nerror\n(A, 1)\n(1, A)\n"
              "(Algebra, 1)\nequal\nerror\nerror\nerror\nerror\nerror\n")
        check(3, "new a\nappend a Hello\nappend a World\nshow a\n"
              "new b\ncopy b a\nshow b\nmove b a\nshow a\nshow b\n"
              "append a More\nshow a\nquit\n",
              "HelloWorld\nHelloWorld\n(empty)\nHelloWorld\nMore\n")
        check(3, "show absent\nappend absent X\nnew a\nappend a X\n"
              "copy a a\nshow a\nmove a a\nappend a Y\nshow a\n"
              "copy absent a\nmove a absent\nshow a\nnew a extra\n"
              "show a\nnew a\nshow a\nclear a\nappend a Z\nshow a\nquit\n",
              "error\nerror\nX\nXY\nerror\nerror\nXY\n"
              "error\nXY\n(empty)\nZ\n")
        check(4, "add 1 1 5\nadd 2 2 8\nadd 3 1 3\nprint\n"
              "filter_course 1\nprint\nsort_priority\nprint\nquit\n",
              "1:1:5 2:2:8 3:1:3\n1:1:5 3:1:3\n1:1:5 3:1:3\n")
        check(4, "print\nadd 1 2 4\nadd 2 1 9\nadd 3 2 9\n"
              "sort_priority\nprint\nfilter_priority 9\nprint\n"
              "add 4 2\nfilter_course 1 extra\nprint\nfoo\n"
              "filter_priority 10\nprint\nquit\n",
              "(empty)\n2:1:9 3:2:9 1:2:4\n2:1:9 3:2:9\n"
              "error\nerror\n2:1:9 3:2:9\nerror\n(empty)\n")
        check(5, "", "acquired lab-printer\nusing lab-printer\n"
              "released lab-printer\nfree\nacquired lab-printer\n"
              "released lab-printer\nerror: simulated failure\nfree\n"
              "acquired lab-printer\nprinted 3 pages on lab-printer\n"
              "pages: 3\nreleased lab-printer\nfree\n")

        for task, finish, show in ((1, "stop", "list"), (2, "quit", "print room"),
                                   (3, "quit", "show missing"), (4, "quit", "print")):
            check(task, f"\n   \n{finish}\n{show}\n", "")

        for _ in range(30):
            journal, commands, output = [], [], []
            for _ in range(80):
                command = RANDOM.choice(["add", "undo", "list", "avg"])
                if command == "add":
                    record = RANDOM.randint(-5, 5), RANDOM.randint(-2, 12)
                    commands.append(f"add {record[0]} {record[1]}")
                    if 0 <= record[1] <= 10:
                        journal.append(record)
                    else:
                        output.append("error: score out of range")
                else:
                    commands.append(command)
                    if command == "undo":
                        if journal:
                            journal.pop()
                        else:
                            output.append("error: nothing to undo")
                    elif command == "list":
                        output.append(" ".join(f"{a}:{b}" for a, b in journal)
                                      or "(empty)")
                    elif journal:
                        mean = sum(b for _, b in journal) / len(journal)
                        output.append(f"{mean:.1f}")
                    else:
                        output.append("error: journal is empty")
            check(1, "\n".join(commands + ["stop"]), "\n".join(output) + "\n")

        for _ in range(30):
            journals = {"room": [], "course": []}
            commands, output = [], []
            for _ in range(80):
                journal = RANDOM.choice(["room", "course"])
                records = journals[journal]
                command = RANDOM.choice(["put", "print", "eq", "flip", "find"])
                if command == "put":
                    first, second = RANDOM.randrange(4), RANDOM.randrange(4)
                    pair = (f"N{first}", second) if journal == "room" else (
                        first, f"C{second}")
                    commands.append(f"put {journal} {pair[0]} {pair[1]}")
                    records.append(pair)
                elif command == "print":
                    commands.append(f"print {journal}")
                    output.append(" ".join(f"({a}, {b})" for a, b in records)
                                  or "(empty)")
                elif command == "eq":
                    i, j = RANDOM.randint(-1, len(records)), RANDOM.randint(-1, len(records))
                    commands.append(f"eq {journal} {i} {j}")
                    output.append(("equal" if records[i] == records[j] else "not equal")
                                  if 0 <= i < len(records) and 0 <= j < len(records)
                                  else "error")
                elif command == "flip":
                    i = RANDOM.randint(-1, len(records))
                    commands.append(f"flip {journal} {i}")
                    output.append(f"({records[i][1]}, {records[i][0]})"
                                  if 0 <= i < len(records) else "error")
                else:
                    name = f"N{RANDOM.randrange(5)}"
                    commands.append(f"find room {name}")
                    pair = next((p for p in journals["room"] if p[0] == name), None)
                    output.append(f"({pair[0]}, {pair[1]})" if pair else "error")
            check(2, "\n".join(commands + ["quit"]), "\n".join(output) + "\n")

        for _ in range(30):
            drafts = {}
            commands, output = [], []
            for _ in range(150):
                command = RANDOM.choice(["new", "append", "copy", "move", "show", "clear"])
                name = RANDOM.choice(["a", "b", "c", "d"])
                if command == "new":
                    commands.append(f"new {name}")
                    drafts[name] = ""
                elif command == "append":
                    text = "X" * RANDOM.randint(1, 30)
                    commands.append(f"append {name} {text}")
                    if name in drafts:
                        drafts[name] += text
                    else:
                        output.append("error")
                elif command in ["copy", "move"]:
                    source = RANDOM.choice(["a", "b", "c", "d"])
                    commands.append(f"{command} {name} {source}")
                    if name not in drafts or source not in drafts:
                        output.append("error")
                    elif command == "copy":
                        drafts[name] = drafts[source]
                    elif name != source:
                        drafts[name], drafts[source] = drafts[source], ""
                else:
                    commands.append(f"{command} {name}")
                    if name not in drafts:
                        output.append("error")
                    elif command == "show":
                        output.append(drafts[name] or "(empty)")
                    else:
                        drafts[name] = ""
            check(3, "\n".join(commands + ["quit"]), "\n".join(output) + "\n")

        for _ in range(30):
            requests, commands, output = [], [], []
            for _ in range(100):
                command = RANDOM.choice(["add", "print", "filter_course",
                                         "filter_priority", "sort_priority"])
                if command == "add":
                    request = RANDOM.randrange(10), RANDOM.randrange(5), RANDOM.randint(-5, 10)
                    commands.append("add " + " ".join(map(str, request)))
                    requests.append(request)
                elif command == "print":
                    commands.append(command)
                    output.append(" ".join(":".join(map(str, r)) for r in requests)
                                  or "(empty)")
                elif command == "sort_priority":
                    commands.append(command)
                    requests.sort(key=lambda r: -r[2])
                else:
                    value = RANDOM.randrange(5)
                    commands.append(f"{command} {value}")
                    requests = [r for r in requests if (r[1] == value
                                if command == "filter_course" else r[2] >= value)]
            check(4, "\n".join(commands + ["quit"]), "\n".join(output) + "\n")

        for name in ("Pair", "Draft", "PrinterGuard"):
            target = build / name
            subprocess.run(compiler + flags + [
                str(ROOT / "tests" / f"{name}.cpp"), "-o", str(target)
            ], check=True)
            result = subprocess.run([str(target)], text=True, capture_output=True,
                                    timeout=15, env=environment)
            if (result.returncode, result.stdout, result.stderr) != (0, "", ""):
                raise AssertionError((name, result))
            checks += 1

        invalid_pair = '#include "Pair.hpp"\n#include <vector>\nPair<std::vector<int>, int> p({}, 0);\n'
        rejected = subprocess.run(compiler + flags + [
            "-I", str(ROOT / "task_2"), "-fsyntax-only", "-x", "c++", "-"
        ], input=invalid_pair, text=True, capture_output=True)
        if rejected.returncode == 0:
            raise AssertionError("Pair accepted a non-printable type")
        checks += 1

    print(f"PASS: {checks} checks")


if __name__ == "__main__":
    main()
