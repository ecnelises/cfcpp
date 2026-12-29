#!/usr/bin/env python3
"""Exercise a subset of LLVM Support against cl on Windows x64.

Use the unmodified conversion, CRC and xxHash sources. The text check
covers all Unicode scalar values. Other calls compare byte-for-byte
output, including conversion errors and short buffers.
"""
import hashlib

from llvm_windows import HERE, arguments, exercise, invoke, lines


def check(args):
    directory = args.source.resolve() / "llvm/lib/Support"
    files = [directory / (name + ".cpp") for name in
             ("ABIBreak", "ConvertUTF", "CRC", "xxhash")]
    reference = {"text": [b"1112064"]}

    def checks(work, exe, target):
        results = {}
        for mode, count in (("text", 1), ("errors", 8 * 5 * 6), ("data", 4097)):
            actual = lines(invoke(work, [exe, mode]))
            if len(actual) != count:
                raise ValueError(f"{mode} produced {len(actual)} lines, expected {count}")
            if target == "cl" and mode not in reference:
                reference[mode] = actual
            for i, (row, expected) in enumerate(zip(actual, reference[mode], strict=True)):
                if row != expected:
                    raise ValueError(f"{mode} row {i} produced {row!r}, expected {expected!r}")
            checked = int(actual[0]) if mode == "text" else count
            results[mode] = {"checks": checked,
                             "output_sha256": hashlib.sha256(b"\n".join(actual)).hexdigest()}
            print(f"  {mode} {checked}/{checked}", flush=True)
        return results

    exercise(args, "SupportSubset", files, HERE / "llvm-support.cpp", checks)


if __name__ == "__main__":
    check(arguments(__doc__))
