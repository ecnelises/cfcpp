#!/usr/bin/env python3
"""Check the private C++ builtin boundary against frontend and library sources."""
import argparse
from collections import Counter
import json
from pathlib import Path
import re
import subprocess
import tomllib

ROOT = Path(__file__).resolve().parents[1]
FAMILIES = {"__builtin_cfcpp_type": "type", "__builtin_cfcpp_trait": "trait"}
# Public and library spellings share one semantic operation. Verify both
# frontend locations and exercise the aliases in each dialect below.
ALIASES = {"__builtin_offsetof": "__builtin_cfcpp_offsetof",
           "__builtin_bit_cast": "__builtin_cfcpp_bit_cast",
           "__builtin_is_implicit_lifetime": "trait.is_implicit_lifetime"}
# The portable draft headers cannot exercise target-only instructions.
# Check these entry points separately, requiring a real source use and a
# successful translation in every mode. Keep their counts out of the VM.
SUPPLEMENTAL = {
    "trait.is_literal_type": ("vm", "public extension",
                              "static_assert(__builtin_cfcpp_trait(is_literal_type, int));\n"
                              "static_assert(__is_literal_type(int));\n"),
    **{"__builtin_" + name: ("vm", "public extension",
                             f'auto value() {{ return __builtin_{name}({args}); }}\n')
       for name, args in {
           "strlen": '"a"', "wcslen": 'L"a"', "u8strlen": 'u8"a"',
           "strchr": '"a", 97', "wcschr": 'L"a", 97',
           "memchr": '"a", 97, 1', "char_memchr": '"a", 97, 1',
           "wmemchr": 'L"a", 97, 1', "u8memchr": 'u8"a", 97, 1',
           "memcmp": '"a", "b", 1', "bcmp": '"a", "b", 1', "wmemcmp": 'L"a", L"b", 1',
           "strcmp": '"a", "b"', "strncmp": '"a", "b", 1',
           "wcscmp": 'L"a", L"b"', "wcsncmp": 'L"a", L"b", 1',
       }.items()},
    **{name: ("vm", "public extension",
              f'auto value() {{ return {name}(' + ('"1"' if "nan" in name else "") + '); }\n')
       for name in ("__builtin_" + operation + suffix
                    for operation in ("huge_val", "inf", "nan", "nans")
                    for suffix in ("", "f", "l"))},
    "__builtin_cfcpp_x86_cpuid": ("x86_64-windows-msvc", "target header",
                                  "#include <cpuid.h>\nvoid leaf(int *p) { __cpuid(p, 0); }\n"),
    "__builtin_ia32_rdtsc": ("x86_64-windows-msvc", "target header",
                             "#include <intrin.h>\nauto read() { return __rdtsc(); }\n"),
    "__builtin_ia32_rdtscp": ("x86_64-windows-msvc", "target header",
                              "#include <intrin.h>\nauto read(unsigned *p) { return __rdtscp(p); }\n"),
    "__builtin_readcyclecounter": ("x86_64-linux", "public extension",
                                   "auto read() { return __builtin_readcyclecounter(); }\n"),
    **{name: ("vm", "public extension",
              f"static_assert(__has_builtin({name})); int count() {{ return ::{name}(1); }}\n")
       for name in ("__builtin_" + operation + suffix
                    for operation in ("clz", "ctz", "popcount", "parity", "ffs", "clrsb")
                    for suffix in ("", "l", "ll"))},
    **{name: ("vm", "public extension",
              f"struct S {{ char c; int i; }}; void clear(S *p) {{ ::{name}(p); }}\n")
       for name in ("__builtin_clear_padding", "__builtin_zero_non_value_bits")},
    "__builtin_frame_address": ("vm", "public extension",
                                "void *frame() { return __builtin_frame_address(0); }\n"),
}
NAME = r"__builtin_\w+"
USE = re.compile(rf"\b{NAME}\b")
SELECTOR = re.compile(r"\s*\(\s*(\w+)")


def catalog():
    groups = tomllib.loads((ROOT / "tests/builtins.toml").read_text())
    result = {}
    for category, families in groups.items():
        if category not in ("semantic", "optimization", "convenience"):
            raise ValueError(f"unknown builtin category {category}")
        for family, names in families.items():
            if family not in ("__builtin", "type", "trait"):
                raise ValueError(f"unknown builtin family {family}")
            for name in names.split():
                key = "__builtin_" + name if family == "__builtin" else f"{family}.{name}"
                if key in result:
                    raise ValueError(f"duplicate classification for {key}")
                result[key] = category
    return result


def frontend():
    # Count selectors separately, even if they have no remaining callers.
    front = ROOT / "src/front"
    locations = {}
    for path in sorted(front.glob("*.*")):
        if path.suffix not in {".cpp", ".hpp"}:
            continue
        family = None
        for number, line in enumerate(path.read_text().splitlines(), 1):
            site = f"{path.relative_to(ROOT)}:{number}"
            for name in re.findall(rf'"({NAME})"', line):
                locations.setdefault(name, site)
            if path.name == "traits.cpp":
                if "Ty Parser::transform()" in line:
                    family = "type"
                elif "Expr Parser::trait()" in line:
                    family = "trait"
                if family:
                    for op in re.findall(r'\bop\s*==\s*"(\w+)"', line):
                        locations.setdefault(f"{family}.{op}", site)
    if not FAMILIES.keys() <= locations.keys():
        raise ValueError("type and trait dispatchers changed")
    for dispatcher in FAMILIES:
        del locations[dispatcher]
    locations.pop("__builtin_cfcpp_", None)  # prefix used to form IR op names
    return locations


def operations(expanded):
    # source_location is a declaration suffix. A builtin can also be
    # another builtin's first operand, so never consume past its name.
    for match in USE.finditer(expanded):
        name = match.group()
        if name in FAMILIES:
            selector = SELECTOR.match(expanded, match.end())
            if not selector:
                raise ValueError(f"missing selector for {name}")
            yield f"{FAMILIES[name]}.{selector[1]}"
        else:
            yield ALIASES.get(name, name)


def library(compiler, standard, headers, portable=False):
    # Expand the library's own macro wrappers with the target preprocessor.
    # Exercise macro-only interfaces that including their headers won't emit.
    source = "".join(f"#include <{h}>\n" for group in ("cpp", "cxx_wrappers", "c_interop")
                     for h in headers[group])
    source += "assert(true); setjmp(env); va_start(ap, last); va_end(ap);\n"
    flags = ["-D__CFCPP_PORTABLE_BIT_COUNTS=1"] if portable else []
    expanded = subprocess.check_output([compiler, "--target=vm", f"-std={standard}",
                                        f"--resource-dir={ROOT / 'lib'}", *flags, "-E", "-"],
                                       input=source, text=True, timeout=60)
    return Counter(operations(expanded))


def check_aliases(compiler, standard):
    source = "struct Item { char tag; int data[2]; };\n"
    for alias in ALIASES:
        source += f"static_assert(__has_builtin({alias}));\n"
    source += """
static_assert(__builtin_offsetof(Item, data[1]) == 8);
static_assert(__builtin_offsetof(Item, data[0]) == __builtin_cfcpp_offsetof(Item, data[0]));
static_assert(__builtin_bit_cast(unsigned, 1.0f) == 0x3f800000u);
static_assert(__builtin_bit_cast(float, 0x40000000u) ==
              __builtin_cfcpp_bit_cast(float, 0x40000000u));
static_assert(__builtin_is_implicit_lifetime(Item));
static_assert(!__builtin_is_implicit_lifetime(int&));
static_assert(__builtin_is_implicit_lifetime(int[]) ==
              __builtin_cfcpp_trait(is_implicit_lifetime, int[]));
"""
    subprocess.run([compiler, "--target=vm", f"-std={standard}", "-fsyntax-only", "-"],
                   input=source, text=True, check=True, timeout=60)


def check_supplemental(compiler, standard, supplemental):
    for name, (target, _, source) in SUPPLEMENTAL.items():
        args = [compiler, f"--target={target}", f"-std={standard}", f"--resource-dir={ROOT / 'lib'}"]
        expanded = subprocess.check_output([*args, "-E", "-"], input=source, text=True, timeout=60)
        uses = Counter(operations(expanded))[name]
        if not uses:
            raise ValueError(f"missing {name} in {standard} probe for {target}")
        subprocess.run([*args, "-fsyntax-only", "-"], input=source, text=True, check=True, timeout=60)
        supplemental[name]["expanded_uses"][standard] = uses


def check(compiler):
    kinds = catalog()
    locations = frontend()
    if ALIASES.keys() & kinds.keys() or not ALIASES.keys() <= locations.keys():
        raise ValueError("missing or multiply classified builtin alias")
    aliases = {key: {"operation": value, "frontend": locations[key]}
               for key, value in ALIASES.items()}
    if SUPPLEMENTAL.keys() & (kinds.keys() | ALIASES.keys()) or not SUPPLEMENTAL.keys() <= locations.keys():
        raise ValueError("missing or multiply classified target or extension builtin")
    supplemental = {key: {"target": target, "category": category, "frontend": locations[key],
                          "expanded_uses": {}}
                    for key, (target, category, _) in SUPPLEMENTAL.items()}
    names = locations.keys() - ALIASES.keys() - SUPPLEMENTAL.keys()
    if not set(ALIASES.values()) <= names:
        raise ValueError("missing canonical builtin spelling")
    if names != kinds.keys():
        raise ValueError(f"unclassified {sorted(names - kinds.keys())}, stale {sorted(kinds.keys() - names)}")
    counts = {}
    bits = {"__builtin_cfcpp_" + op for op in ("popcount", "clz", "ctz")}
    for standard, headers in json.loads((ROOT / "lib/drafts.json").read_text()).items():
        check_aliases(compiler, standard)
        check_supplemental(compiler, standard, supplemental)
        default = library(compiler, standard, headers)
        portable = library(compiler, standard, headers, portable=True)
        if not bits <= default.keys() or portable != {k: v for k, v in default.items() if k not in bits}:
            raise ValueError(f"unexpected portable bit-count boundary in {standard}")
        counts[standard] = default
    callers = set().union(*counts.values())
    if names != callers:
        raise ValueError(f"missing dispatch {sorted(callers - names)}, no header use {sorted(names - callers)}")
    rows = {key: {"category": kinds[key], "frontend": locations[key],
                  "expanded_uses": {s: c[key] for s, c in counts.items()}}
            for key in sorted(names)}
    by_standard = {s: Counter(kinds[name] for name in uses) for s, uses in counts.items()}
    return {"format": "cfcpp.builtins/1", "target": "vm", "counts": Counter(kinds.values()),
            "by_standard": by_standard, "operations": rows, "aliases": aliases,
            "supplemental": supplemental}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, default=ROOT / "build/bin/cfcpp")
    parser.add_argument("--json", type=Path, required=True)
    args = parser.parse_args()
    report = check(args.compiler)
    args.json.parent.mkdir(parents=True, exist_ok=True)
    args.json.write_text(json.dumps(report, indent=2) + "\n")
    print(f"{len(report['operations'])} builtin operations", dict(report["counts"]))
