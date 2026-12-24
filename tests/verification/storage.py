#!/usr/bin/env python3
"""Compare the checked VM with an independent, bit-by-bit storage model."""
import argparse
from collections import Counter
from hashlib import sha256
from itertools import product
import json
from pathlib import Path
import subprocess


# Each string holds the low bit first. Operations on bit strings avoid
# depending on the interpreter's byte tags and its two partial-byte masks.
SYMBOLS = "0EI1"
ERRORS = {"E": "E.vm.erroneous.uninitialized", "I": "E.vm.ub.uninitialized"}
RULES = ("field", "copy", "scalar", "assign", "overwrite")
LOCATION = {"file": "observation.cpp", "line": 1, "column": 1}


def known(n):
    return f"{n:08b}"[::-1]


def collapse(bits):
    """One scalar has one value category irrespective of the field width."""
    for symbol in ("I", "E"):
        if symbol in bits:
            return symbol * len(bits)
    return bits


def expected(rule, bits, start, width):
    end = start + width
    field = bits[start:end]
    if rule in ("field", "copy"):
        result = field
    elif rule == "scalar":
        result = collapse(bits)[start:end]
    elif rule == "assign":
        # Assign the selected scalar into a different field of a known byte.
        base = known(0x96)
        result = base[:8 - end] + collapse(field) + base[8 - start:]
    elif rule == "overwrite":
        result = bits[:start] + known(0x69)[:width] + bits[end:]
    else:
        raise ValueError(rule)
    for symbol in ("I", "E"):
        if symbol in result:
            return ERRORS[symbol]
    return int(result[::-1], 2)


def patterns(mode):
    if mode == "sample":
        yield from ("00000000", "11111111", "01E10I01", "EEEEEEEE", "IIIIIIII",
                    "EEEEIEIE", "01010101", "111E1111", "I0000000", "0000000I")
    elif mode == "values":
        for bits in product(SYMBOLS, repeat=8):
            yield "".join(bits)
    else:
        # Exhaust all 3^8 initialization maps with an alternating known
        # pattern. Also check all 256 fully defined numeric values.
        for symbols in product("KEI", repeat=8):
            yield "".join(b if s == "K" else s for s, b in zip(symbols, known(0xa5)))
        for n in range(256):
            if n != 0xa5:
                yield known(n)


class Function:
    def __init__(self, name, params, result):
        self.code = []
        self.json = {"name": name, "params": params, "return": result, "code": self.code}
        self.args = [self.emit("arg", kind, imm=i) for i, kind in enumerate(params)]

    def emit(self, op, kind=None, *operands, **attrs):
        node = {"op": op, **attrs}
        if operands:
            node["args"] = operands
        if kind:
            node.update(type=kind, id=len(self.code) + 1)
        self.code.append(node)
        return node.get("id")

    def alloc(self, size=1):
        return self.emit("alloc", "ptr", imm=size, extra=1)

    def byte(self, value):
        return self.emit("const", "u8", imm=value)


def populate():
    # Index into four live objects to obtain a known zero, an erroneous
    # byte, an indeterminate byte or a known one. No arithmetic operates on
    # the selected byte. A numeric observation would fail at that point.
    fn = Function("populate", ["ptr"] + ["i64"] * 8, "void")
    dst, *indices = fn.args
    emit = fn.emit
    sources = fn.alloc(4)
    raw = fn.alloc()
    emit("call", None, raw, symbol="__cf_indeterminate")
    emit("store", None, sources, fn.byte(0))
    unknown = emit("add", "ptr", sources, emit("const", "i64", imm=2))
    emit("copy", None, unknown, raw, imm=1)
    one = emit("add", "ptr", sources, emit("const", "i64", imm=3))
    emit("store", None, one, fn.byte(1))
    for offset, index in enumerate(indices):
        src = emit("add", "ptr", sources, index)
        bit = emit("load", "u8", src, byte_transfer=True)
        emit("store_bits", None, dst, bit, imm=1, extra=offset)
    emit("ret")
    return fn.json


def observe(rule, start, width):
    fn = Function(rule, ["i64"] * 8, "i32")
    emit = fn.emit
    src, dst = fn.alloc(), fn.alloc()
    emit("call", None, src, *fn.args, symbol="populate")
    field = {"imm": width, "extra": start}
    if rule == "field":
        observed = emit("load_bits", "u8", src, loc=LOCATION, **field)
    elif rule == "copy":
        emit("store_bits", None, dst, fn.byte(7), imm=3, extra=2)
        emit("copy", None, dst, src, imm=1)
        byte = emit("load_bits", "u8", dst, byte_transfer=True, **field)
        emit("store", None, src, byte)
        observed = emit("load", "u8", src, loc=LOCATION)
    elif rule == "scalar":
        byte = emit("load", "u8", src, byte_transfer=True)
        emit("store", None, dst, byte)
        observed = emit("load_bits", "u8", dst, loc=LOCATION, **field)
    elif rule == "assign":
        byte = emit("load_bits", "u8", src, byte_transfer=True, **field)
        emit("store", None, dst, fn.byte(0x96))
        emit("store_bits", None, dst, byte, imm=width, extra=8 - start - width)
        observed = emit("load", "u8", dst, loc=LOCATION)
    elif rule == "overwrite":
        emit("store_bits", None, src, fn.byte(0x69), **field)
        observed = emit("load", "u8", src, loc=LOCATION)
    else:
        raise ValueError(rule)
    emit("ret", None, emit("cast", "i32", observed))
    return fn.json


def module(start, width):
    functions = [populate(), *(observe(rule, start, width) for rule in RULES)]
    return {"format": "cfcpp.ir/1", "target": "vm", "standard": "c++26", "functions": functions}


def census(rule, width, mode):
    """Independent combinatorial counts check both coverage and precedence."""
    n = 8 if rule == "scalar" else 8 - width if rule == "overwrite" else width
    defined, extras = (2, 0) if mode == "values" else (1, 255)
    choices = defined + 2
    outside = choices ** (8 - n)
    return Counter({"return": defined ** n * outside + extras,
                    ERRORS["E"]: ((defined + 1) ** n - defined ** n) * outside,
                    ERRORS["I"]: choices ** 8 - (defined + 1) ** n * outside})


def check_field(options, start, width, inputs):
    data = (json.dumps(module(start, width), sort_keys=True, separators=(",", ":")) + "\n").encode()
    key = sha256(data).hexdigest()
    path = options.artifacts / (key + ".cfir")
    path.write_bytes(data)
    command = [options.bin / "cfcpp-vm", "--batch", "-O2", path]
    counts = {rule: Counter() for rule in RULES}
    for first in range(0, len(inputs), 512):
        trials = []
        for bits in inputs[first:first + 512]:
            args = [SYMBOLS.index(b) for b in bits]
            for rule in RULES:
                req = {"id": rule + "." + bits, "entry": rule, "args": args}
                trials.append((json.dumps(req), rule, bits))
        lines = "".join(request + "\n" for request, _, _ in trials)
        p = subprocess.run(command, input=lines.encode(), capture_output=True, timeout=120)
        if p.returncode or p.stderr:
            raise RuntimeError((path, p.returncode, p.stderr[:1000]))
        for i, (trial, line) in enumerate(zip(trials, p.stdout.splitlines(), strict=True), 1):
            request, rule, bits = trial
            row = json.loads(line)
            want = expected(rule, bits, start, width)
            if isinstance(want, int):
                ok = (row.get("status") == "ok" and "error" not in row and
                      row.get("result") == want and row.get("stdout") == row.get("stderr") == "")
                category = "return"
            else:
                error = row.get("error", {})
                ok = (row.get("status") == "error" and "result" not in row and
                      error.get("code") == want and error.get("location") == LOCATION)
                category = want
            if not (ok and row.get("format") == "cfcpp.vm.result/1" and
                    row.get("line") == i and row.get("id") == rule + "." + bits):
                case = {"module": str(path), "request": json.loads(request),
                        "start": start, "width": width, "expected": want, "observed": row}
                replay = path.with_suffix(".jsonl")
                replay.write_text(request + "\n")
                raise AssertionError(json.dumps(case, indent=2))
            counts[rule][category] += 1
    for rule, actual in counts.items():
        if actual.total() != len(inputs):
            raise AssertionError((rule, width, actual))
        if options.mode != "sample" and actual != census(rule, width, options.mode):
            raise AssertionError((rule, width, actual, census(rule, width, options.mode)))
    return {"start": start, "width": width, "module_sha256": key, "rules": counts}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=Path("build/bin"))
    parser.add_argument("--json", type=Path, default=Path("build/storage.json"))
    parser.add_argument("--artifacts", type=Path, default=Path("build/storage"))
    parser.add_argument("--mode", choices=("sample", "maps", "values"), default="maps",
                        help="exercise examples, every initialization map or every bit value")
    options = parser.parse_args()
    options.artifacts.mkdir(parents=True, exist_ok=True)
    options.json.parent.mkdir(parents=True, exist_ok=True)
    inputs = list(patterns(options.mode))
    if len(set(inputs)) != {"sample": 10, "maps": 6816, "values": 65536}[options.mode]:
        raise AssertionError("incorrect number of distinct input states")
    totals, fields = Counter(), []
    for width in range(1, 9):
        for start in range(9 - width):
            field = check_field(options, start, width, inputs)
            fields.append(field)
            for counter in field["rules"].values():
                totals.update(counter)
        print(f"width {width}, {len(fields)} fields, {totals.total()} observations", flush=True)
    report = {"format": "cfcpp.storage/1", "standard": "c++26", "mode": options.mode,
              "inputs": len(inputs), "symbols": SYMBOLS, "counts": totals,
              "observations": totals.total(), "fields": fields}
    options.json.write_text(json.dumps(report, sort_keys=True, indent=2) + "\n")
    print(dict(totals))


if __name__ == "__main__":
    main()
