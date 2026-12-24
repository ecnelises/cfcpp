#!/usr/bin/env python3
"""Run the same closed jobs through native and WebAssembly embeddings."""
import argparse
from copy import deepcopy
import gzip
import json
from pathlib import Path
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import checked_job


STANDARDS = {p.stem: p for p in sorted((ROOT / "tests/programs/standards").glob("*.cpp"))}
LIBRARY = {"records", "ranges", "modules", "expected-23", "expected-26"} | {
    name for name, path in STANDARDS.items() if "#include" in path.read_text()}
REJECTIONS = {"fold": "E.overload.ambiguous", "unicode": "E.parse",
              "fallthrough": "E.attribute.fallthrough", "likelihood": "E.attribute.likelihood",
              "expected-26": "E.static_assert"}


def job(name, source, edition=23, **opts):
    project = {"roots": ["main.cpp"], "files": [{"path": "main.cpp", "utf8": source}]}
    return dict({"schema": "cfcpp.request/1", "operation": "run", "project": project,
                 "id": name, "profile": {"edition": str(edition)}}, **opts)


def corpus():
    yield job("check", "static_assert(sizeof(void*)==8);", operation="check")
    yield job("tiny", "int main(){return 42;}")
    yield job("overloads", (ROOT / "examples/overloads.cpp").read_text(),
              observe=["overloads"], overload_name="pick")
    yield job("specializations", (ROOT / "examples/specializations.cpp").read_text(),
              "future", observe=["specializations"])
    sample = json.loads((ROOT / "examples/requests/range-23.json").read_bytes())
    for year in (20, 23, 26):
        yield job("range-" + str(year), sample["project"]["files"][0]["utf8"], year, observe=["lifetime"])
    yield job("layout", """#if !defined(__CFCPP__) || (defined(__wasm__) || defined(__EMSCRIPTEN__))
#error host leaked
#endif
static_assert(sizeof(long)==8 && sizeof(void*)==8 && char(-1)<0);
int main(){int a[3]={0,0,42}; int *p=a+2; return p-a==2 ? *p : 0;}""")
    yield job("constexpr", (ROOT / "examples/sum.cpp").read_text())
    yield job("unicode", '\ufeff#define BAD )\r\n#line 42 "src"\r\n/* 🐈 */int a=BAD;\r\n')
    yield job("fold", (ROOT / "tests/conformance/cases/templates/constraint-fold.cpp").read_text())
    yield job("binary", 'extern "C" int getchar();extern "C" int putchar(int);int main(){putchar(getchar());return putchar(getchar());}',
              run={"stdin_hex": "00ff"})
    yield job("u64", 'extern "C" unsigned long test(unsigned long n){return n;}',
              run={"entry": "test", "args": ["18446744073709551615"]})
    yield job("i64", 'extern "C" long test(long n){return n;}',
              run={"entry": "test", "args": ["-9223372036854775808"]})
    yield job("nan", 'extern "C" double test(){return __builtin_cfcpp_bit_cast(double,0x7ff8000000000042UL);}',
              run={"entry": "test"})
    yield job("zero", 'extern "C" double test(){return -0.0;}', run={"entry": "test"})
    yield job("clock", 'int main(){return __TIME__[0]+__TIME__[1];}')
    yield job("large", 'extern "C" void *malloc(unsigned long);int main(){return malloc(4294967328UL)!=nullptr;}')
    yield job("steps", 'int main(){for(;;){}}', limits={"vm_steps": 10})
    yield job("trace", 'int d;struct G{~G(){++d;}};int main(){int a[]{1};for(int i=0;i<1500;++i)for(auto x:(G{},a)){}return d;}',
              observe=["lifetime"], limits={"trace_events": 128})
    yield job("erroneous", "int main(){int n;return n;}", 26)
    yield job("records", (ROOT / "examples/records.cpp").read_text())
    yield job("ranges", '#include <ranges>\nint main(){int n=0;for(auto i:std::views::iota(0,10)) n+=i;return n;}')
    roots = ["examples/modules/" + f for f in ("main.cpp", "area.cpp", "geometry.cppm", "point.cppm")]
    yield job("modules", "", project={"roots": roots, "files": [
        {"path": path, "utf8": (ROOT / path).read_text()} for path in roots]})
    for name, path in STANDARDS.items():
        yield job(name, path.read_text(), int(name.split("-", 1)[0]))
    fixtures = ROOT / "tests/conformance/cases"
    source = (fixtures / "library/expected-void-move.cpp").read_text()
    for year in (23, 26):
        yield job(f"expected-{year}", source, year)
    yield job("assume", (fixtures / "language/assume-condition.cpp").read_text())
    yield job("likelihood", (fixtures / "diagnostics/likelihood-conflict.cpp").read_text(), 20)
    yield job("fallthrough", (fixtures / "diagnostics/fallthrough-nested.cpp").read_text())
    yield job("fenv", "int main(){return __builtin_cfcpp_fenv_get()!=0;}")


def validate(name, result):
    if name in REJECTIONS:
        assert result["translation"]["status"] == "rejected"
        assert result["diagnostics"][-1]["code"] == REJECTIONS[name]
    elif name == "check":
        assert result["translation"]["status"] == "accepted"
    elif name in ("steps", "large", "erroneous"):
        assert result["diagnostics"][-1]["code"] == {
            "steps": "E.vm.limit", "large": "E.vm.limit", "erroneous": "E.vm.erroneous.uninitialized"}[name]
    else:
        execution = result.get("execution", {})
        assert execution.get("status") == "returned", (name, result["diagnostics"][:1])
        if name in ("nan", "zero"):
            assert execution["return"]["bits"] == {"nan": "0x7ff8000000000042", "zero": "0x8000000000000000"}[name]
        else:
            expected = {"tiny": 42, "overloads": 42, "specializations": 42, "range-20": 1, "layout": 42, "constexpr": 45, "binary": 255,
                        "assume": 42, "expected-23": 42, **dict.fromkeys(STANDARDS, 42),
                        "u64": 2**64 - 1, "i64": -2**63, "clock": 96, "trace": 1500, "ranges": 45, "fenv": 1}
            assert execution["return"]["decimal"] == str(expected.get(name, 0)), (name, execution)
        if name == "binary":
            assert execution["stdout_hex"] == "00ff"
        if name == "trace":
            assert result["evidence"]["trace_truncated"]
        if name == "overloads":
            events = result["overloads"]["events"]
            assert events[1]["reason"] == "constraints"
            assert events[events[-1]["selected"] - 1]["parameters"] == ["int"]
        if name == "specializations":
            assert result["specializations"]["events"][1]["reason"]["code"] == "E.type.reference"


def compare(name, actual, native):
    if name == "fenv":
        assert actual["job"] == "failed" and actual["diagnostics"][0]["code"] == "E.worker.fenv"
        return
    assert actual["manifest"]["provider"] == "wasm64-emscripten/1"
    expected = deepcopy(native)
    expected["manifest"]["provider"] = "wasm64-emscripten/1"
    assert actual == expected, (name, [k for k in actual.keys() | expected.keys() if actual.get(k) != expected.get(k)])


def run(args):
    dest = args.build / "browser"
    pack = json.loads((dest / "pack.json").read_bytes())
    library = json.loads((dest / ("lib-" + pack["sha256"] + ".json")).read_bytes())
    cases = list(corpus())
    requests, native, times = [], {}, {}
    for case in cases:
        name = case["id"]
        request = deepcopy(case)
        if name in LIBRARY:
            request["project"]["files"].extend(library)
            request["project"]["resources"] = "lib"
        raw = json.dumps(request, ensure_ascii=False, separators=(",", ":")).encode()
        requests.append(raw)
        start = time.perf_counter()
        data = subprocess.check_output([args.build / "wire"], input=raw, timeout=30)
        times[name] = {"c_client_ms": round((time.perf_counter() - start) * 1000, 2)}
        response = native[name] = json.loads(data)
        assert response["manifest"]["revision"] == pack["revision"]
        validate(name, response)
        if args.isolated:
            start = time.perf_counter()
            separate = checked_job.run(raw, args.build / "bin/cfcpp")
            times[name]["isolated_ms"] = round((time.perf_counter() - start) * 1000, 2)
            assert json.loads(separate) == response, name

    data = subprocess.check_output(["node", ROOT / "tests/worker.mjs", dest],
                                   input=b"\n".join(requests), timeout=90)
    for name, line in zip(native, data.splitlines(), strict=True):
        compare(name, json.loads(line), native[name])
    print(f"{len(cases)-1} native/Wasm comparisons and one explicit fenv refusal passed", flush=True)
    assets = {}
    for filename in ["engine.wasm", "engine.mjs", "api.mjs", "client.mjs", "worker.mjs",
                     "pack.json", "lib-" + pack["sha256"] + ".json"]:
        blob = (dest / filename).read_bytes()
        assets[filename] = {"bytes": len(blob), "gzip": len(gzip.compress(blob, mtime=0))}
    report = {"revision": pack["revision"], "assets": assets, "cases": times}
    if args.browser:
        from worker_browser import browser_test
        report["browser"] = browser_test(dest, cases, native, times, assets, compare, LIBRARY)
    if args.json:
        args.json.write_text(json.dumps(report, indent=2) + "\n")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--build", type=Path, default=Path("build"))
    parser.add_argument("--isolated", action="store_true")
    parser.add_argument("--browser", action="store_true")
    parser.add_argument("--json", type=Path)
    run(parser.parse_args())
