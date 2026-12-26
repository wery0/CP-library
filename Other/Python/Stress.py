import argparse
import subprocess
from pathlib import Path
from tempfile import NamedTemporaryFile, TemporaryDirectory


def compile_file(path, exe):
    source = path if path.suffix == ".cpp" else Path(str(path) + ".cpp")
    subprocess.run(["g++", "-std=c++20", str(source), "-o", str(exe)], check=True)
    return exe


def run(exe, data=b""):
    return subprocess.run([str(exe)], input=data, stdout=subprocess.PIPE,
                          check=True, timeout=args.timeout).stdout


def save_case(data):
    with NamedTemporaryFile(dir=".", prefix="stress-", suffix=".txt", delete=False) as f:
        f.write(data)
    print("Failing input saved to", f.name, flush=True)


parser = argparse.ArgumentParser()
parser.add_argument("generator", type=Path)
parser.add_argument("good", type=Path)
parser.add_argument("bad", type=Path)
parser.add_argument("--tests", type=int, default=500)
parser.add_argument("--timeout", type=float, default=5)
args = parser.parse_args()
if args.tests <= 0 or args.timeout <= 0:
    parser.error("tests and timeout must be positive")

with TemporaryDirectory() as tmp:
    gen = compile_file(args.generator, Path(tmp) / "gen.exe")
    good = compile_file(args.good, Path(tmp) / "good.exe")
    bad = compile_file(args.bad, Path(tmp) / "bad.exe")
    for i in range(args.tests):
        print("----------------- Test", i + 1, "-----------------", flush=True)
        data = run(gen)
        try:
            expected = run(good, data)
            actual = run(bad, data)
        except (subprocess.CalledProcessError, subprocess.TimeoutExpired):
            save_case(data)
            raise
        if actual != expected:
            save_case(data)
            print("Input:", data)
            print("Good:", expected)
            print("Bad:", actual)
            raise SystemExit(1)
    print("All tests passed")
