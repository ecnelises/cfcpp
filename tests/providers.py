#!/usr/bin/env python3
"""Build a private fixture tree for the disk and memory provider comparison."""
import argparse
import json
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def prepare(work, driver):
    shutil.copytree(ROOT / "lib", work / "lib")
    shutil.copytree(ROOT / "examples", work / "examples")
    (work / "inc").mkdir()
    fixtures = {
        "inc/n.h": b"#pragma once\nconstexpr int n=42;\n",
        "include.cpp": b'''#if !__has_include(<n.h>) || __has_include("no.h")
#error wrong lookup
#endif
#include <n.h>
#include "inc/./n.h"
int main(){return n;}''',
        "inc/unit.h": b"#define OFFSET 2\ninline int get(){return 40;}",
        "header.cpp": b"import <unit.h>;\nint main(){return get()+OFFSET;}",
        "data": bytes([42, 0, 255]),
        "empty": b"",
        "binary.cpp": b'''#if __has_embed("empty") != __STDC_EMBED_EMPTY__ || __has_embed("no.h")
#error wrong embed
#endif
unsigned char a[]={
#embed "data" limit(2)
};
static_assert(sizeof(a)==2);
int main(){return a[0]+a[1];}''',
        "unicode.cpp": "// 🐈\r\nint main(){return 42;}\r\n".encode(),
        "missing.cpp": b'#include "no.h"\n',
        "inc/error.h": b"#define BAD )\nint x = BAD;\n",
        "macro.cpp": b'#include <error.h>\n',
        "answer.cppm": b"export module answer;\nexport constexpr int get(){return 42;}",
        "client.cpp": b"import answer;\nint main(){return get();}",
        "range.cpp": b'''int d=0; struct G { ~G(){ ++d; } };
int main(){ int a[]{42}; for(auto x : (G{},a)) return d; return 2; }''',
    }
    for name, data in fixtures.items():
        (work / name).write_bytes(data)
    for dest, source in (("fold", "templates/constraint-fold"), ("auto", "vm/auto-indeterminate"),
                         ("union", "vm/active-union-subbad")):
        shutil.copyfile(ROOT / f"tests/conformance/cases/{source}.cpp", work / f"{dest}.cpp")
    subprocess.run([driver, "--target=vm", "--precompile", "answer.cppm", "-o", "answer.cfmi"],
                   cwd=work, check=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=Path("build/bin"))
    parser.add_argument("--consumer", type=Path, default=Path("build/providers"))
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        prepare(Path(tmp), args.bin.resolve() / "cfcpp")
        rows = subprocess.check_output([args.consumer.resolve()], cwd=tmp, timeout=90).splitlines()
        reports = [json.loads(row) for row in rows]
        traces = {row["standard"]: row for row in reports if "lifetime" in row}
        for standard in ("c++20", "c++23", "c++26"):
            command = [args.bin.resolve() / "cfcpp", "--run", "--json", "--trace-lifetime",
                       "-std=" + standard, "examples/range-lifetime.cpp"]
            cli = json.loads(subprocess.check_output(command, cwd=tmp, timeout=30))
            if cli != traces[standard]:
                raise AssertionError(f"lifetime trace differs in {standard}: {cli} vs {traces[standard]}")
        print(f"{len(rows)} disk/memory comparisons and {len(traces)} CLI traces passed")
