#!/usr/bin/env python3
"""Run every GMP test program in a directory and report which ones fail.

Usage:  run_gmp_tests.py <out_dir>/gmp_tests [--filter mpz-] [--jobs N]

The directory is the one //src/gmp-ninja/tests:gmp_tests fills: one .exe per
test plus libgmp.dll.  A test passes if it exits with 0.  On a non-Windows
host the programs are run through wine.  The exit code of this script is the
number of tests that did not pass.
"""
# Keeps annotations such as list[str] from being evaluated, which fails
# before Python 3.9; 3.7 is the newest there is for Windows XP.
from __future__ import annotations

import argparse
import concurrent.futures as cf
import os
import shutil
import subprocess
import sys
import tempfile
import time


def run_one(exe: str, test_dir: str, timeout: int) -> tuple:
    cmd = [os.path.join(test_dir, exe)]
    env = dict(os.environ)
    if os.name != "nt":
        cmd.insert(0, "wine")
        env.setdefault("WINEDEBUG", "-all")
    start = time.time()
    # Each test gets a scratch directory of its own to run in: several of
    # them write a temp file with the same fixed name (mpz-io and mpq-io both
    # use io.tmp) and would trip over each other when run in parallel.
    # libgmp.dll is still found, since Windows looks next to the .exe first.
    scratch = tempfile.mkdtemp(prefix="gmp_test_")
    try:
        r = subprocess.run(cmd, cwd=scratch, env=env, timeout=timeout,
                           stdin=subprocess.DEVNULL,
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        status, output = r.returncode, r.stdout
    except subprocess.TimeoutExpired as e:
        status, output = "timeout", e.stdout or b""
    finally:
        shutil.rmtree(scratch, ignore_errors=True)
    return exe, status, output.decode(errors="replace"), time.time() - start


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("test_dir", help="Directory holding the test .exe files.")
    p.add_argument("--filter", default="",
                   help="Only run tests whose name contains this text.")
    p.add_argument("--jobs", type=int, default=os.cpu_count() or 2)
    p.add_argument("--timeout", type=int, default=1800,
                   help="Seconds before a single test is given up on.")
    args = p.parse_args()

    test_dir = os.path.abspath(args.test_dir)
    tests = sorted(f for f in os.listdir(test_dir)
                   if f.lower().endswith(".exe") and args.filter in f)
    if not tests:
        sys.exit("no test programs found in " + test_dir)

    failed = []
    skipped = []
    with cf.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futures = [pool.submit(run_one, t, test_dir, args.timeout)
                   for t in tests]
        for fu in cf.as_completed(futures):
            exe, status, output, secs = fu.result()
            ok = status == 0
            # 77 is the automake convention for "not applicable here", e.g.
            # a test for an asm-only function this CPU tune doesn't have.
            skip = status == 77
            if skip:
                skipped.append(exe)
            print("%-4s %-32s %6.1fs" % (
                "PASS" if ok else "SKIP" if skip else "FAIL", exe, secs))
            if not ok and not skip:
                failed.append(exe)
                print("     exit status: %s" % status)
                for line in output.strip().splitlines()[-15:]:
                    print("     | " + line)
            sys.stdout.flush()

    print()
    print("%d of %d tests passed, %d skipped, %d failed" % (
        len(tests) - len(failed) - len(skipped), len(tests), len(skipped),
        len(failed)))
    for exe in sorted(failed):
        print("  FAILED: " + exe)
    sys.exit(len(failed))


if __name__ == "__main__":
    main()
