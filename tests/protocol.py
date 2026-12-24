#!/usr/bin/env python3
"""Exercise the same length-delimited jobs through the CLI and a C11 client."""
import argparse
from copy import deepcopy
import json
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SAMPLE = ROOT / "examples/requests/range-23.json"
BASE = {"schema": "cfcpp.request/1", "id": "test", "operation": "run"}
checks = 0


def schema(which):
    data = json.loads((ROOT / "docs/schemas" / (which + "-1.json")).read_text())
    try:
        from jsonschema import Draft202012Validator as Validator
    except ImportError:
        return None
    Validator.check_schema(data)
    return Validator(data)


def job(source, **options):
    return dict(BASE, project={"roots": ["m.cpp"], "files": [{"path": "m.cpp", "utf8": source}]},
                **options)


def submit(request, status="completed", cancel=False):
    global checks
    if isinstance(request, dict):
        if request_schema and status == "completed":
            request_schema.validate(request)
        request = json.dumps(request).encode()
    results = []
    for command in ([driver, "--request"], [args.consumer] + (["--cancel"] if cancel else [])):
        p = subprocess.run(command, input=request, capture_output=True, check=True, timeout=30)
        assert not p.stderr, p.stderr
        results.append(json.loads(p.stdout))
    result, other = results
    assert result == other, (result, other)
    assert result["schema"] == "cfcpp.result/1" and result["job"] == status, result
    if result_schema:
        result_schema.validate(result)
    checks += 1
    return result


def replay(saved, failure=None):
    result = subprocess.run([driver, "--replay", "-"], input=json.dumps(saved).encode(),
                            capture_output=True, timeout=30)
    if failure:
        assert result.returncode == 1 and not result.stdout and failure in result.stderr, result
    else:
        assert result.returncode == 0 and json.loads(result.stdout) == saved, result


def compare_driver(request, response):
    source = request["project"]["files"][0]
    with tempfile.TemporaryDirectory() as folder:
        (Path(folder) / source["path"]).write_text(source["utf8"], encoding="utf-8")
        command = [driver.absolute(), "--run", "--json", "--trace-lifetime",
                   "-std=" + request["profile"]["edition"], source["path"]]
        native = json.loads(subprocess.check_output(command, cwd=folder))
    events = deepcopy(response["lifetime"])
    for event in events["events"]:
        del event["location"]["span"], event["location"]["site_id"]
    assert events == native["lifetime"], (events, native)
    execution = response["execution"]
    assert execution["return"]["decimal"] == str(native["result"])
    assert execution["steps"] == str(native["steps"])
    assert execution["stdout_utf8"] == native["stdout"]
    assert execution["stderr_utf8"] == native["stderr"]


def specialization_tests():
    source = (ROOT / "examples/specializations.cpp").read_text()
    packed = subprocess.check_output(["python3", "scripts/request.py", "--std", "future",
                                      "--trace-specializations", "examples/specializations.cpp"], cwd=ROOT)
    request = json.loads(packed)
    assert request["observe"] == ["specializations"]
    run = submit(request)
    replay(run)
    assert run["execution"]["return"]["decimal"] == "42"
    assert not run["diagnostics"] and not run["evidence"]["trace_truncated"]
    report = run["specializations"]
    assert report["format"] == "cfcpp.specializations/1"
    assert report["standard"] == "future" and report["proposals"] == []
    events = report["events"]
    assert [e["id"] for e in events] == list(range(1, 10))
    assert [e["attempt"] for e in events if "attempt" in e] == [1, 1, 4, 4, 7, 7]
    assert [e["outcome"] for e in events if "outcome" in e] == [
        "substitution-failed", "primary", "viable", "partial", "constraints-unsatisfied", "primary"]
    assert events[6]["entity"] == "variable"
    reason = events[1]["reason"]
    assert reason["code"] == "E.type.reference"
    assert reason["location"]["span"]["begin"] == source.index("&")
    check = submit(dict(request, operation="check"))
    assert check["specializations"] == report and "execution" not in check
    plain = submit(dict(request, observe=[]))
    assert plain["execution"] == run["execution"] and "specializations" not in plain
    for limit in (0, 1, len(events)):
        limited = submit(dict(request, limits={"trace_events": limit}, observe=["specializations", "lifetime"]))
        assert limited["specializations"]["events"] == events[:limit]
        assert limited["evidence"]["trace_truncated"] == (limit < len(events))
        assert limited["specializations"]["truncated"] == (limit < len(events))
        assert limited["execution"] == plain["execution"]
    rejected = submit(job(source + "static_assert(false);", operation="check", observe=["specializations"]))
    assert rejected["translation"]["status"] == "rejected"
    assert rejected["specializations"]["events"][1]["outcome"] == "substitution-failed"
    replay(rejected)
    for edition, why in [("c++26", "require"), ("future", "unavailable")]:
        result = submit(dict(BASE, operation="profile.resolve",
                             profile={"edition": edition, "proposals": ["p9999r0"]}), "failed")
        assert why in result["diagnostics"][0]["message"]


def overload_tests():
    source = (ROOT / "examples/overloads.cpp").read_text()
    request = job(source, observe=["overloads"], overload_name="pick")
    result = submit(request)
    replay(result)
    assert result["execution"]["return"]["decimal"] == "42"
    log = result["overloads"]
    assert log["format"] == "cfcpp.overloads/1" and not log["truncated"]
    events = log["events"]
    begin, *rows, end = events
    assert begin["arguments"] == ["int"] and begin["location"]["span"]["file"] == "m.cpp"
    assert all(r["attempt"] == begin["id"] for r in [*rows, end])
    assert len(rows) == 6
    assert {r.get("reason") for r in rows} == {
        "constraints", "deduction", "too-few-arguments", "argument-conversion", "conversion-sequence", None}
    assert end["outcome"] == "selected"
    winner = events[end["selected"] - 1]
    assert winner["outcome"] == "selected" and winner["ranks"] == [0]
    assert source.encode()[winner["start"]["span"]["begin"]:winner["end"]["span"]["end"]] == b"int pick(int) { return 42; }"
    assert submit(dict(request, operation="check"))["overloads"] == log
    assert submit(dict(request, overload_name="absent"))["overloads"]["events"] == []
    assert "overloads" not in submit(job(source))
    for limit in (0, 2, len(events)):
        limited = submit(dict(request, limits={"trace_events": limit}))
        assert limited["overloads"]["events"] == events[:limit]
        assert limited["evidence"]["trace_truncated"] == (limit < len(events))
    later = ("namespace N { struct X {}; int f(X); }\n"
             "int f(long); int main(){return f(N::X{});}\n"
             "namespace N { int f(X){return 42;} }")
    trace = submit(job(later, observe=["overloads"], overload_name="f"))["overloads"]["events"]
    selected = trace[trace[-1]["selected"] - 1]
    assert selected["added_by_adl"] and selected["defined"]
    assert selected["location"]["line"] == 1
    assert later.encode()[selected["start"]["span"]["begin"]:selected["end"]["span"]["end"]] == b"int f(X){return 42;}"
    assert not trace[1]["added_by_adl"] and not trace[1]["defined"]
    sfinae = ("template<class T> typename T::type f(T); "
              "int f(...){return 42;} int main(){return f(7);}")
    substitution = submit(job(sfinae, observe=["overloads"]))["overloads"]["events"][1]
    assert substitution["reason"] == "substitution"
    assert substitution["diagnostic"]["code"] == "E.lookup.type"
    assert substitution["diagnostic"]["location"]["span"]["file"] == "m.cpp"
    for decl, outcome in [
            ("int f(long); int f(unsigned);", "ambiguous"),
            ("int f(int) = delete;", "deleted"),
            ("template<class T> int f(T) requires(false);", "no-match")]:
        rejected = submit(job(decl + " int main(){return f(1);}", operation="check", observe=["overloads"]))
        assert rejected["translation"]["status"] == "rejected"
        trace = rejected["overloads"]["events"]
        assert trace[-1]["outcome"] == outcome
        if outcome == "no-match":
            assert trace[1]["reason"] == "constraints"
        replay(rejected)


def tests():
    caps = submit(dict(BASE, operation="capabilities"))["capabilities"]
    assert len(caps["profiles"]) == 4 and caps["revision"]
    assert "specializations" in caps["observations"]
    assert "overloads" in caps["observations"]
    overload_tests()
    specialization_tests()
    assert submit(dict(BASE, operation="profile.resolve", profile={"edition": "c++2c"}))["profile"]["draft"] == "n5050"
    sample = json.loads(SAMPLE.read_text())
    original = submit(sample, cancel=True)
    assert json.loads(subprocess.check_output([driver, "--request", SAMPLE])) == original
    assert original["manifest"]["profile"]["unresolved"]
    replay({}, b"E.replay.input")
    wrong = deepcopy(original)
    wrong["manifest"]["revision"] = "other"
    replay(wrong, b"E.replay.version")
    wrong = deepcopy(original)
    wrong["execution"]["return"]["decimal"] = "9"
    replay(wrong, b"E.replay.mismatch")
    for edition, draft, result in [(20, "n4861", "1"), (23, "n4950", "0"), (26, "n5050", "0")]:
        profile = dict(sample["profile"], edition=f"c++{edition}", draft=draft)
        request = dict(sample, profile=profile)
        response = submit(request)
        assert submit(response["manifest"]["request"]) == response
        replay(response)
        compare_driver(request, response)
        assert response["execution"]["return"] == {"type": "i32", "decimal": result}
        a, b, c = response["lifetime"]["events"]
        assert a["kind"] == "range.temporary"
        end, read = (b, c) if edition == 20 else (c, b)
        assert end["kind"] == "lifetime.end" and end["cause"] == a["id"]
        assert read["decimal"] == result and int(b["step"]) < int(c["step"])
        assert a["location"]["span"]["begin"] == sample["project"]["files"][0]["utf8"].index("{},a")
        plain = submit(dict(request, observe=[]))
        assert "lifetime" not in plain and plain["execution"] == response["execution"]
    assert submit(dict(sample, limits={"trace_events": 1}))["evidence"]["trace_truncated"]

    bad = job('#include "a.h"\n', operation="check")
    header = '\ufeff#define BAD )\r\n#line 80 "generated"\r\n/* 🐈 */ int x = BAD;\r\n'
    bad["project"]["files"].append({"path": "a.h", "utf8": header})
    response = submit(bad)
    assert response["translation"]["status"] == "rejected" and "execution" not in response
    replay(response)
    loc = response["diagnostics"][0]["location"]
    assert loc["file"] == "generated" and loc["span"]["file"] == "a.h"
    assert loc["span"]["begin"] == header.encode().rindex(b"BAD")
    assert loc["span"]["utf16"]["start"] == {"line": 2, "character": 17}
    assert loc["macro_spellings"][0]["begin"] == header.encode().index(b")")
    missing = submit(job('#include "/etc/hosts"\n', operation="check"))
    assert missing["translation"]["status"] == "rejected"
    assert submit(job("#warning note\nint i;", operation="check"))["diagnostics"][0]["code"] == "W.cpp"
    embed = job('unsigned char x[]={\n#embed "bytes"\n}; int main(){return x[0]+x[1];}', profile={"edition": "26"})
    embed["project"]["files"].append({"path": "bytes", "hex": "2a00ff"})
    assert submit(embed)["execution"]["return"]["decimal"] == "42"
    echo = 'extern "C" unsigned long echo(unsigned long n){return n;}'
    big = "18446744073709551615"
    assert submit(job(echo, run={"entry": "echo", "args": [big]}))["execution"]["return"] == {"type": "u64", "decimal": big}
    signed = 'extern "C" long echo(long n){return n;}'
    minimum = "-9223372036854775808"
    assert submit(job(signed, run={"entry": "echo", "args": [minimum]}))["execution"]["return"] == {"type": "i64", "decimal": minimum}
    floating = submit(job('extern "C" double test(){return -0.0;}', run={"entry": "test"}))
    assert floating["execution"]["return"]["bits"] == "0x8000000000000000"
    rng = 'extern "C" int rand(); int main(){return rand();}'
    seeded = [submit(job(rng, run={"seed": str(n)})) for n in (0, 1, 0)]
    assert seeded[0] == seeded[2] and seeded[0]["execution"] != seeded[1]["execution"]
    replay(seeded[0])
    streams = 'extern "C" int putchar(int); extern "C" int getchar(); int main(){putchar(getchar());putchar(getchar());return 45;}'
    assert submit(job(streams, run={"stdin_hex": "00ff"}))["execution"]["stdout_hex"] == "00ff"
    limited = submit(job(streams, run={"stdin_hex": "002a"}, limits={"output_bytes": 1}), "limit")
    replay(limited)
    assert limited["execution"]["stdout_utf8"] == "\0"
    assert submit(job("int main(){for(;;){}}", limits={"vm_steps": 11}), "limit")["diagnostics"][0]["code"] == "E.vm.limit"
    for edition, behavior, code in (("23", "undefined", "ub"), ("26", "erroneous", "erroneous")):
        trap = submit(job("int main(){int x; return x;}", profile={"edition": edition}))
        replay(trap)
        assert trap["execution"]["status"] == "trapped" and trap["execution"]["behavior"] == behavior
        assert trap["diagnostics"][0]["code"] == f"E.vm.{code}.uninitialized"
    for request in (b"{", b'{"schema":false,"schema":false}', b"\xff", b"{}\x00", {},
                    dict(sample, schema="cfcpp.request/9"), dict(sample, extra=True),
                    dict(sample, profile={"target": "wasm64"}), dict(sample, profile={"draft": "n4861"}),
                    dict(sample, project={"roots": ["m"], "files": [{"path": "../m", "utf8": ""}]}),
                    dict(sample, project={"roots": ["m"], "files": [{"path": "m", "utf8": ""}, {"path": "./m", "hex": ""}]}),
                    dict(sample, limits={"vm_steps": -1}), dict(sample, run={"stdin_hex": "ff", "stdin_utf8": ""}),
                    dict(sample, run={"seed": "4294967296"}), dict(sample, run={"args": [1]}),
                    dict(sample, run={"args": ["18446744073709551616"]}), dict(sample, observe=["unknown"])):
        assert submit(request, "failed")["diagnostics"]
    assert submit(dict(sample, limits={"result_bytes": 1024}), "limit")["diagnostics"][0]["code"] == "E.result.limit"
    assert submit(b" " * (caps["request_bytes"] + 1), "limit")["diagnostics"][0]["code"] == "E.request.limit"
    assert submit(sample) == original


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--bin", type=Path, default=Path("build/bin"))
    parser.add_argument("--consumer", type=Path, default=Path("build/wire"))
    args = parser.parse_args()
    driver = args.bin / "cfcpp"
    request_schema, result_schema = schema("request"), schema("result")
    tests()
    print(f"{checks} CLI/C comparisons passed, schema validation {'enabled' if request_schema else 'unavailable'}")
