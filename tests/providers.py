#!/usr/bin/env python3
"""Build a private fixture tree for the disk and memory provider comparison."""
import argparse
import json
from pathlib import Path
import shutil
import subprocess
import sys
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
                         ("union", "vm/active-union-subbad"),
                         ("old", "language/range-for-lifetime-old"), ("order", "language/range-for-lifetime-order"),
                         ("common", "language/active-union-common"), ("constant", "diagnostics/active-union-commonc")):
        shutil.copyfile(ROOT / f"tests/conformance/cases/{source}.cpp", work / f"{dest}.cpp")
    subprocess.run([driver, "--target=vm", "--precompile", "answer.cppm", "-o", "answer.cfmi"],
                   cwd=work, check=True)


def check_packer(work):
    command = [sys.executable, ROOT / "scripts/request.py", "--check"]
    data = subprocess.check_output(command + ["--file", "data", "unicode.cpp"], cwd=work)
    job = json.loads(data)
    assert job["operation"] == "check"
    files = {item["path"]: item for item in job["project"]["files"]}
    assert set(files) == {"data", "unicode.cpp"} and files["data"]["hex"] == "2a00ff"
    assert files["unicode.cpp"]["utf8"].encode() == (work / "unicode.cpp").read_bytes()
    invalid = [["../escape"], ["missing.cpp", "--file", "./missing.cpp"]]
    try:
        (work / "outside.cpp").symlink_to(ROOT / "examples/sum.cpp")
    except OSError as error:
        if getattr(error, "winerror", None) != 1314:  # ERROR_PRIVILEGE_NOT_HELD
            raise
        print("Skipping symbolic link check: no Windows symlink privilege")
    else:
        invalid.append(["outside.cpp"])
    for bad in invalid:
        result = subprocess.run(command + bad, cwd=work, capture_output=True)
        assert result.returncode == 2 and not result.stdout and b"error:" in result.stderr


def without_sites(value):
    if isinstance(value, list):
        return [without_sites(item) for item in value]
    if isinstance(value, dict):
        return {k: without_sites(v) for k, v in value.items()
                if k not in ("site_id", "span", "macro_spellings")}
    return value


def compare_snapshot(work, driver, wire, row):
    roots, standard, expected = row["roots"], row["standard"], row["expected"]
    command = [sys.executable, ROOT / "scripts/request.py", "--std", standard, "-Iinc", "--module-path", "."]
    if "lifetime" in expected:
        command.append("--trace-lifetime")
    if roots[0] in ("examples/records.cpp", "examples/modules/main.cpp"):
        command.append("--stdlib")
    for asset in ("inc/n.h", "inc/unit.h", "inc/error.h", "data", "empty", "answer.cfmi"):
        command.extend(["--file", asset])
    request = subprocess.check_output(command + roots, cwd=work, timeout=30)
    # Neither engine invocation has the fixture directory as its working directory.
    result = subprocess.check_output([driver, "--request"], input=request, timeout=90)
    assert result.rstrip(b"\n") == subprocess.check_output([wire], input=request, timeout=90), roots
    assert result == subprocess.check_output([driver, "--replay"], input=result, timeout=90), roots
    response = json.loads(result)
    assert response["job"] == "completed", (roots, standard, response["diagnostics"])
    if "code" in expected:
        code = expected["code"]
        assert without_sites(response["diagnostics"][-1]) == expected, (roots, standard, code)
        if code.startswith("E.vm."):
            execution = response["execution"]
            assert execution["status"] == "trapped"
            assert execution["behavior"] == ("undefined" if code.startswith("E.vm.ub.") else "erroneous")
        else:
            assert response["translation"]["status"] == "rejected" and "execution" not in response
        return
    execution = response["execution"]
    assert execution["status"] == "returned", roots
    assert execution["return"]["decimal"] == str(expected["result"]), roots
    assert execution["steps"] == str(expected["steps"]), roots
    assert execution["stdout_utf8"] == expected["stdout"] and execution["stderr_utf8"] == expected["stderr"]
    assert without_sites(response.get("lifetime")) == expected.get("lifetime"), roots


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=Path("build/bin"))
    parser.add_argument("--consumer", type=Path, default=Path("build/providers"))
    parser.add_argument("--wire", type=Path, default=Path("build/wire"))
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        prepare(Path(tmp), args.bin.resolve() / "cfcpp")
        rows = subprocess.check_output([args.consumer.resolve()], cwd=tmp, timeout=90).splitlines()
        reports = [json.loads(row) for row in rows]
        check_packer(Path(tmp))
        for row in reports:
            compare_snapshot(Path(tmp), args.bin.resolve() / "cfcpp", args.wire.resolve(), row)
        traces = {row["standard"]: row["expected"] for row in reports if "lifetime" in row["expected"]}
        for standard in ("c++20", "c++23", "c++26"):
            command = [args.bin.resolve() / "cfcpp", "--run", "--json", "--trace-lifetime",
                       "-std=" + standard, "examples/range-lifetime.cpp"]
            cli = json.loads(subprocess.check_output(command, cwd=tmp, timeout=30))
            if cli != traces[standard]:
                raise AssertionError(f"lifetime trace differs in {standard}: {cli} vs {traces[standard]}")
        print(f"{len(rows)} disk/memory/JSON/C comparisons, replays and {len(traces)} CLI traces passed")
