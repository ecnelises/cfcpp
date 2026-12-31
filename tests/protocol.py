#!/usr/bin/env python3
"""Exercise the same length-delimited jobs through the CLI and a C11 client."""
import argparse
from copy import deepcopy
from itertools import permutations
import json
from pathlib import Path
import subprocess
import sys
import tempfile

from object_sets import object_set_tests
from scheduling import library_schedules, schedule_tests
from unwinding import unwind_tests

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


def argument_orders():
    source = (ROOT / "examples/argument-order.cpp").read_text()
    plain = submit(job(source, observe=["lifetime"]))
    observed = submit(job(source, observe=["lifetime"], analysis={"mode": "record"}))
    assert observed["execution"] == plain["execution"]
    assert observed["lifetime"] == plain["lifetime"]
    assert observed["diagnostics"] == plain["diagnostics"] == []
    assert observed["execution"]["return"]["decimal"] == "42"
    recorded = observed["analysis"]
    assert recorded["remaining_branches"] == 1 and not recorded["modeled_orders_exhausted"]
    site, = recorded["sites"]
    assert site["kind"] == "argument-order" and site["rule"] == "expr.call"
    assert site["behavior"] == "unspecified" and site["callee"] == "digits"
    assert site["location"]["span"]["file"] == "m.cpp"
    assert site["alternatives"] == ["left-first", "right-first"]
    left = {"site": site["id"], "occurrence": 1, "order": "left-first"}
    right = dict(left, order="right-first")
    assert recorded["paths"][0]["choices"] == [left]
    for bound in (1, 2, 4):
        options = {"mode": "explore", "max_paths": bound}
        report = submit(job(source, analysis=options, observe=["lifetime"]))
        replay(report)
        assert report["evidence"]["paths"] == min(2, bound)
        assert not report["evidence"]["exhaustive"]
        assert report["lifetime"] == plain["lifetime"]
        assert report["execution"] == plain["execution"]
        exploration = report["analysis"]
        assert exploration["sites"] == [site]
        assert exploration["modeled_orders_exhausted"] == (bound >= 2)
        assert exploration["remaining_branches"] == int(bound == 1)
        assert exploration["limits_hit"] == (["path-bound"] if bound == 1 else [])
        assert exploration["steps"] == str(sum(int(p["execution"]["steps"]) for p in exploration["paths"]))
        assert exploration["paths"][0] == recorded["paths"][0]
        if bound == 1:
            continue
        assert exploration["witnessed_violations"] == 1
        second = exploration["paths"][1]
        assert second["choices"] == [right]
        assert second["assessment"] == "witnessed-violation"
        assert second["diagnostics"][0]["code"] == "E.vm.ub.division"
        assert second["execution"]["behavior"] == "undefined"
    for path in exploration["paths"]:
        result = submit(job(source, analysis={"mode": "replay", "choices": path["choices"]}))
        assert result["execution"] == path["execution"]
        assert result["diagnostics"] == path["diagnostics"]
        replay(result)
    for choices, word in [([], "missing"), ([left, right], "unused"),
                          ([dict(left, occurrence=2)], "occurrence"),
                          ([dict(left, site="elsewhere")], "elsewhere")]:
        bad = submit(job(source, analysis={"mode": "replay", "choices": choices}), "failed")
        diagnostic = bad["diagnostics"][0]
        assert diagnostic["code"] == "E.analysis.replay" and word in diagnostic["message"]
    for options in [{"mode": "record", "choices": []}, {"mode": "explore", "max_paths": 17},
                    {"mode": "record", "max_choices": 0}, {"mode": "other"},
                    {"mode": "replay", "choices": [dict(left, order="other")]}, {"mode": "replay"}]:
        submit(job(source, analysis=options), "failed")
    submit(job(source, operation="check", analysis={"mode": "record"}), "failed")
    rejected = submit(job("int main(;", analysis={"mode": "record"}))
    assert "analysis" not in rejected and rejected["translation"]["status"] == "rejected"

    digits = "int digits(int a, int b){return a * 10 + b;}\n"
    loop = digits + """int main() {
      int sum = 0;
      for (int k=0; k<2; ++k) { int i=1; sum=sum*100+digits(i++, i++); }
      return sum;
    }"""
    options = {"mode": "explore", "max_paths": 8}
    full = submit(job(loop, analysis=options))
    paths = full["analysis"]["paths"]
    assert [p["execution"]["return"]["decimal"] for p in paths] == ["1212", "1221", "2112", "2121"]
    assert all([c["occurrence"] for c in p["choices"]] == [1, 2] for p in paths)
    assert full["analysis"]["modeled_orders_exhausted"]
    assert full == submit(job(loop, analysis=options))
    for bound in (1, 2, 3):
        partial = submit(job(loop, analysis=dict(options, max_paths=bound)))["analysis"]
        assert partial["paths"] == paths[:bound]
        assert partial["remaining_branches"] == [2, 1, 1][bound-1]
    limited = submit(job(loop, analysis=dict(options, max_choices=1)))["analysis"]
    assert len(limited["paths"]) == 2 and limited["unrecorded"] == "2"
    assert limited["limits_hit"] == ["choice-bound"] and not limited["modeled_orders_exhausted"]
    assert limited["paths"][0]["execution"] == paths[0]["execution"]
    # A partial record must never silently select defaults in replay mode.
    truncated = limited["paths"][0]["choices"]
    short = submit(job(loop, analysis={"mode": "replay", "choices": truncated, "max_choices": 1}),
                   "failed")
    assert short["diagnostics"][0]["code"] == "E.analysis.replay"
    assert "missing" in short["diagnostics"][0]["message"]
    branch = digits + """int i=1;
    int read(){return i++;}
    int main(){if(digits(read(), read()) == 21) return 7; return digits(read(), read());}"""
    split = submit(job(branch, analysis=options))["analysis"]
    assert [p["execution"]["return"]["decimal"] for p in split["paths"]] == ["34", "43", "7"]
    assert [len(p["choices"]) for p in split["paths"]] == [2, 2, 1]
    exhausted = submit(job(loop, analysis=options, limits={"vm_steps": 1}), "limit")
    assert exhausted["analysis"]["paths"][0]["assessment"] == "resource-limit"
    assert not exhausted["analysis"]["modeled_orders_exhausted"]
    missing = submit(job("int missing(); int main(){return missing();}", analysis=options))
    assert missing["analysis"]["paths"][0]["assessment"] == "model-unavailable"
    assert not missing["analysis"]["modeled_orders_exhausted"]


def nested_orders():
    prefix = """int seen;
int note(int digit) { seen = seen * 10 + digit; return digit; }
int pair(int a, int b) { return a + b; }
int triple(int a, int b, int c) { return a + b + c; }
int four(int a, int b, int c, int d) { return a + b + c + d; }
"""
    options = {"mode": "explore", "max_paths": 16}

    def explore(expression, expected):
        source = prefix + "int main(){ " + expression + "; return seen; }"
        report = submit(job(source, analysis=options))
        replay(report)
        analysis = report["analysis"]
        paths = analysis["paths"]
        assert [int(p["execution"]["return"]["decimal"]) for p in paths] == expected
        assert len({p["execution"]["steps"] for p in paths}) == 1
        assert submit(job(source))["execution"] == paths[0]["execution"]
        for path in paths:
            repeat = submit(job(source, analysis={"mode": "replay", "choices": path["choices"]}))
            assert repeat["execution"] == path["execution"]
            assert repeat["analysis"]["paths"] == [path]
        return source, analysis

    # The first instruction belongs both to the outer call and to its
    # left child. Reversing the parent changes the next dynamic site.
    nested = "pair(pair(note(1),note(2)),pair(note(3),note(4)))"
    source, tree = explore(nested, [1234, 1243, 2134, 2143, 3412, 3421, 4312, 4321])
    assert tree["modeled_orders_exhausted"] and len(tree["sites"]) == 3
    left = tree["paths"][0]["choices"]
    right = tree["paths"][4]["choices"]
    assert [c["site"] for c in right] == [left[i]["site"] for i in (0, 2, 1)]
    truncated = submit(job(source, analysis=dict(options, max_choices=1)))["analysis"]
    assert [p["unrecorded"] for p in truncated["paths"]] == ["2", "2"]
    assert truncated["limits_hit"] == ["choice-bound"]
    assert not truncated["modeled_orders_exhausted"]

    def orders(n):
        return [list(order) for order in permutations(range(1, n + 1))]

    def digits(items):
        return int("".join(map(str, items)))

    source, trio = explore("triple(note(1),note(2),note(3))", [digits(p) for p in orders(3)])
    assert trio["modeled_orders_exhausted"] and trio["remaining_branches"] == 0
    assert trio["sites"][0]["alternatives"] == orders(3)
    assert [p["choices"][0]["order"] for p in trio["paths"]] == orders(3)
    decision = trio["paths"][0]["choices"][0]
    for invalid in ([1, 1, 2], [1, 2, 4], [1, 2], [0, 1, 2], [1, 2, 3, 4, 5]):
        submit(job(source, analysis={"mode": "replay", "choices": [dict(decision, order=invalid)]}), "failed")
    wrong = dict(decision, order="left-first")
    mismatch = submit(job(source, analysis={"mode": "replay", "choices": [wrong]}), "failed")
    assert mismatch["diagnostics"][0]["code"] == "E.analysis.replay"

    expr = "triple(note(1),pair(note(2),note(3)),note(4))"
    expected = []
    for order in orders(3):
        for middle in (23, 32):
            expected.append(digits([1, middle, 4][i - 1] for i in order))
    _, mixed = explore(expr, expected)
    assert mixed["modeled_orders_exhausted"]
    assert set(len(p["choices"]) for p in mixed["paths"]) == {2}

    expr = "four(note(1),note(2),note(3),note(4))"
    source, quartet = explore(expr, [digits(p) for p in orders(4)[:16]])
    assert quartet["remaining_branches"] == 8 and quartet["limits_hit"] == ["path-bound"]
    assert quartet["sites"][0]["alternatives"] == orders(4)
    assert not quartet["modeled_orders_exhausted"]
    final = dict(quartet["paths"][0]["choices"][0], order=[4, 3, 2, 1])
    reverse = submit(job(source, analysis={"mode": "replay", "choices": [final]}))
    assert reverse["execution"]["return"]["decimal"] == "4321"
    replay(reverse)


def order_boundaries():
    header = """int seen;
int note(int n){ seen = seen * 10 + n; return n; }
int pair(int a,int b){return a+b;}
struct Sum { virtual int add(int a, int b){return a + b;} } sum;
Sum& receiver(){ note(1); return sum; }
auto choose(){ note(1); return &pair; }
"""
    options = {"mode": "explore", "max_paths": 16}
    for call in ("receiver().add(note(2),note(3))", "choose()(note(2),note(3))"):
        source = header + "int main(){" + call + ";return seen;}"
        analysis = submit(job(source, analysis=options))["analysis"]
        assert not analysis["excluded_sites"]
        assert [p["execution"]["return"]["decimal"] for p in analysis["paths"]] == ["123", "132"]
        for p in analysis["paths"]:
            other = submit(job(source, analysis={"mode": "replay", "choices": p["choices"]}))
            assert other["execution"] == p["execution"]

    # Different calls reach the same excluded site. An uncalled function
    # should never appear, and the count is over executions on all paths.
    source = header + """
int five(int a,int b,int c,int d,int e){return a+b+c+d+e;}
int unused(){return five(1,2,3,4,5);}
int ignore(int a, ...){return a;}
int ref(int& a,int b){return a+b;}
int main(){
    int s=0;
    for(int i=0;i<2;++i) s+=five(1,2,3,4,5);
    s+=ignore(2,3);
    s=ref(s,1);
    s+=pair(s ? 3 : 5, 2);
    return s+pair(note(1),note(3));
}
"""
    report = submit(job(source, analysis=options))
    replay(report)
    analysis = report["analysis"]
    assert [p["execution"]["return"]["decimal"] for p in analysis["paths"]] == ["42", "42"]
    assert [p["excluded_calls"] for p in analysis["paths"]] == ["5", "5"]
    assert analysis["modeled_orders_exhausted"] and analysis["unlisted_executions"] == "0"
    assert [(site["callee"], site["reason"], site["executions"])
            for site in analysis["excluded_sites"]] == [
        ("five", "argument-count", "4"), ("ignore", "variadic", "2"),
        ("ref", "parameter-type", "2"), ("pair", "unsupported-instruction", "2")]
    for site in analysis["excluded_sites"]:
        assert site["location"]["span"]["file"] == "m.cpp"

    many = "int f(int a, ...){return a;}int main(){for(int i=0;i<2;++i){" + "f(1,2);" * 66 + "}}"
    counted = submit(job(many, analysis=options))["analysis"]
    assert len(counted["excluded_sites"]) == 64
    assert {s["executions"] for s in counted["excluded_sites"]} == {"2"}
    assert counted["paths"][0]["excluded_calls"] == "132" and counted["unlisted_executions"] == "4"


def object_events():
    source = """void* operator new(decltype(sizeof(0)), void*) noexcept;
struct X { int n; };
int main() {
    const X* old = new const X{7};
    new (const_cast<X*>(old)) const X{42};
    const X* current = __builtin_launder(old);
    int result = current->n;
    delete current;
    return result;
}

extern "C" void* malloc(decltype(sizeof(0)));
extern "C" void free(void*);
void* operator new(decltype(sizeof(0)) n) { return malloc(n); }
void operator delete(void* p) noexcept { free(p); }
void* operator new(decltype(sizeof(0)), void* p) noexcept { return p; }
void operator delete(void* p, decltype(sizeof(0))) noexcept { free(p); }
"""

    def observed(program):
        normal = submit(job(program))
        checked = submit(job(program, observe=["lifetime"]))
        assert normal["execution"] == checked["execution"]
        assert normal["diagnostics"] == checked["diagnostics"]
        replay(checked)
        log = checked["lifetime"]
        assert not log["truncated"]
        assert [e["id"] for e in log["events"]] == list(range(1, len(log["events"]) + 1))
        return checked, [e for e in log["events"] if "storage" in e]

    good, events = observed(source)
    assert good["execution"]["return"]["decimal"] == "42"
    first, changed, used = events[:3]
    assert [e["kind"] for e in events[:3]] == ["object.begin", "object.begin", "pointer.launder"]
    assert [e["operation"] for e in events[:3]] == ["new", "placement-new", "launder"]
    assert [e["location"]["line"] for e in events[:3]] == [4, 5, 6]
    assert {e["type"] for e in events} == {"X"}
    assert {e["storage"] for e in events} == {1}
    assert all(e["offset"] == "0" and e["bytes"] == "4" for e in events)
    assert "cause" not in first and first["generation"] == 1
    assert not changed["transparent"] and changed["cause"] == first["id"]
    assert changed["previous_type"] == "X"
    assert used["cause"] == changed["id"] and used["previous_generation"] == 1
    assert used["generation"] == changed["generation"] == 2

    bad, events = observed(source.replace("__builtin_launder(old)", "old"))
    assert bad["execution"]["behavior"] == "undefined"
    assert bad["diagnostics"][0]["code"] == "E.vm.ub.lifetime"
    stale = events[-1]
    assert stale["kind"] == "pointer.stale" and stale["cause"] == changed["id"]
    assert stale["location"]["line"] == 7
    assert (stale["previous_generation"], stale["generation"]) == (1, 2)

    code = source.replace("const X", "X").replace("const_cast<X*>(old)", "old")
    code = code.replace("    new (old)", "    old->~X();\n    new (old)")
    transparent, events = observed(code)
    assert transparent["execution"]["return"]["decimal"] == "42"
    assert events[1]["kind"] == "object.end" and events[1]["cause"] == events[0]["id"]
    assert events[2]["transparent"] and events[2]["cause"] == events[1]["id"]
    assert {e["generation"] for e in events} == {1}

    for bound in (0, 1, 2):
        limited = submit(job(source, limits={"trace_events": bound}, observe=["lifetime"]))
        assert limited["execution"] == good["execution"]
        assert limited["lifetime"]["truncated"] and limited["evidence"]["trace_truncated"]
        assert limited["lifetime"]["events"] == good["lifetime"]["events"][:bound]

    # The second slot can be replaced without touching the history of
    # either neighbor in the same allocation.
    slots = """void* operator new(decltype(sizeof(0)), void*) noexcept;
struct X { int n; };
int main() {
    alignas(X) unsigned char pool[3*sizeof(X)];
    auto left = new (pool) const X{10};
    auto middle = new (pool + sizeof(X)) const X{1};
    auto right = new (pool + 2*sizeof(X)) const X{30};
    new (pool + sizeof(X)) const X{2};
    return __builtin_launder(left)->n + __builtin_launder(middle)->n + right->n;
}
void* operator new(decltype(sizeof(0)), void* p) noexcept { return p; }
"""
    report, events = observed(slots)
    assert report["execution"]["return"]["decimal"] == "42"
    assert [e["offset"] for e in events] == ["0", "4", "8", "4", "0", "4"]
    assert [e["generation"] for e in events] == [1, 2, 3, 4, 1, 4]
    assert [e.get("cause") for e in events] == [None, None, None, 2, 1, 4]
    assert {e["storage"] for e in events} == {1}
    assert events[3]["previous_generation"] == 2 and not events[3]["transparent"]
    bad, events = observed(slots.replace("__builtin_launder(middle)", "middle"))
    assert bad["diagnostics"][0]["code"] == "E.vm.ub.lifetime"
    assert events[-1]["cause"] == 4 and events[-1]["previous_generation"] == 2

    overlap = """void* operator new(decltype(sizeof(0)), void*) noexcept;
struct Pair { int a, b; };
struct Item { int n; };
struct Both { Item x, y; };
int main() {
    alignas(Pair) unsigned char pool[4*sizeof(int)];
    auto first = new (pool) Pair{40, 0};
    auto last = new (pool + sizeof(Pair)) Pair{0, 2};
    auto both = new (pool + sizeof(int)) Both{{39},{3}};
    return both->x.n + both->y.n;
}
void* operator new(decltype(sizeof(0)), void* p) noexcept { return p; }
"""
    report, events = observed(overlap)
    assert report["execution"]["return"]["decimal"] == "42"
    assert [e["operation"] for e in events] == [
        "placement-new", "placement-new", "storage-reuse", "storage-reuse", "placement-new"]
    assert [(e["kind"], e["offset"], e["bytes"], e["cause"]) for e in events[2:4]] == [
        ("object.end", "0", "8", 1), ("object.end", "8", "8", 2)]
    for expr, cause in [("first->a", 3), ("last->b", 4)]:
        bad, events = observed(overlap.replace("both->x.n + both->y.n", expr))
        assert bad["diagnostics"][0]["code"] == "E.vm.ub.lifetime"
        stale = events[-1]
        assert stale["kind"] == "pointer.stale" and stale["type"] == "Pair"
        assert stale["cause"] == cause and stale["generation"] == 0
    for bound in [2, 3, 4]:
        limited = submit(job(overlap, limits={"trace_events": bound}, observe=["lifetime"]))
        assert limited["execution"] == report["execution"]
        assert limited["lifetime"]["truncated"]
        assert limited["lifetime"]["events"] == report["lifetime"]["events"][:bound]

    nested = """void* operator new(decltype(sizeof(0)), void* p) noexcept { return p; }
struct Item { int n; };
struct Box { int id; alignas(Item) unsigned char bytes[sizeof(Item)]; };
struct Outer { int id; alignas(Box) unsigned char data[sizeof(Box)]; };
int main() {
    Outer outer{1};
    auto box = new (outer.data) Box{2};
    auto old = new (box->bytes) const Item{0};
    new (box->bytes) const Item{39};
    return outer.id + box->id + __builtin_launder(old)->n;
}
"""
    report, events = observed(nested)
    assert report["execution"]["return"]["decimal"] == "42"
    assert [e["generation"] for e in events] == [2, 3, 4, 4]
    assert [e["offset"] for e in events] == ["4", "8", "8", "8"]
    assert [e.get("cause") for e in events] == [None, None, 2, 3]
    bad, events = observed(nested.replace("__builtin_launder(old)", "old"))
    assert bad["diagnostics"][0]["code"] == "E.vm.ub.lifetime"
    assert events[-1]["cause"] == 3 and events[-1]["previous_generation"] == 3



def proposal_tests():
    source = """#include <cstdint>
using namespace std::integer_literals;
int main() { return 40i8 + 2u8; }
"""
    for revision in range(3):
        paper = f"P1280R{revision}"
        profile = {"edition": "future", "proposals": [paper.lower(), paper]}
        resolved = submit(dict(BASE, operation="profile.resolve", profile=profile))
        assert resolved["profile"]["proposals"] == [paper]
        request = job(source, profile=profile)
        project = request["project"]
        project["resources"] = "lib"
        for name in ("cstdint", "__cf/version_cstdint", "__cf/integer_literals"):
            path = "lib/c++/include/" + name
            project["files"].append({"path": path, "utf8": (ROOT / path).read_text()})
        result = submit(request)
        assert result["execution"]["return"]["decimal"] == "42"
        assert result["manifest"]["profile"]["proposals"] == [paper]
        assert result["manifest"]["request"]["profile"] == profile
        replay(result)
    conflict = {"edition": "future", "proposals": ["P1280R2", "p1280r0"]}
    result = submit(dict(BASE, operation="profile.resolve", profile=conflict), "failed")
    assert "conflicts" in result["diagnostics"][0]["message"]


def resolution_tests():
    issue = "CWG3189-20260519"
    data = subprocess.check_output([sys.executable, "scripts/request.py", "--std", "future",
                                    "--resolution", issue.lower(), "--resolution", issue,
                                    "examples/union-destructor.cpp"], cwd=ROOT)
    request = json.loads(data)
    profile = request["profile"]
    assert profile["resolutions"] == [issue.lower(), issue]
    baseline = submit(dict(request, profile={"edition": "future"}))
    assert baseline["diagnostics"][0]["code"] == "E.dtor.deleted"
    result = submit(request)
    assert result["execution"]["return"]["decimal"] == "42"
    assert result["manifest"]["profile"]["resolutions"] == [issue]
    assert result["manifest"]["request"]["profile"] == profile
    replay(result)
    for invalid in (dict(profile, defect_policy="as-written"),
                    dict(profile, edition="c++26"),
                    dict(profile, resolutions=["CWG3189-20260518"])):
        submit(dict(BASE, operation="profile.resolve", profile=invalid), "failed")


def validate_semantics(report):
    log = report["semantics"]
    assert log["format"] == "cfcpp.semantics/1"
    events = log["events"]
    last = {}
    for i, e in enumerate(events, 1):
        assert e["id"] == i and e["phase"] == "frontend" and e["rule"]
        assert "site_id" not in e["location"] or "span" in e["location"]
        if "parent" in e:
            assert 0 < e["parent"] < i
            parent = events[e["parent"] - 1]
            assert parent["unit"] == e["unit"]
            if parent["tentative"]:
                assert e["tentative"]
        if "entity_id" in e:
            entity = e["entity_id"]
            assert 0 < entity <= i
            assert events[entity - 1]["unit"] == e["unit"]
            assert e.get("previous") == last.get(entity)
            last[entity] = i
        else:
            assert "previous" not in e
    return events


def semantic_tests():
    example = "examples/instantiations.cpp"
    request = json.loads(subprocess.check_output(
        [sys.executable, "scripts/request.py", "--trace-semantics", example], cwd=ROOT))
    source = request["project"]["files"][0]["utf8"]
    assert request["observe"] == ["semantics"]
    run = submit(request)
    replay(run)
    plain = submit(dict(request, observe=[]))
    assert run["execution"] == plain["execution"] and "semantics" not in plain
    assert run["execution"]["return"]["decimal"] == "42" and not run["diagnostics"]
    assert not run["semantics"]["truncated"] and not run["evidence"]["trace_truncated"]
    events = validate_semantics(run)
    assert all(e["outcome"] != "interrupted" for e in events)

    def by_kind(kind):
        return [e for e in events if e["kind"] == kind]

    named = next(e for e in by_kind("template.class.name") if e["template"] == "Cell")
    assert named["location"]["span"]["begin"] == source.index("Cell<int>")
    assert named["outcome"] == "pending"
    updated = [e for e in by_kind("template.rebind") if e["entity_id"] == named["id"]]
    assert len(updated) == 1 and updated[0]["definition"]["line"] > named["declaration"]["line"]
    completed = next(e for e in by_kind("template.class.complete") if e["entity_id"] == named["id"])
    assert completed["selection"] == "primary" and completed["outcome"] == "complete"
    assert completed["instantiation_epoch"] >= completed["definition_epoch"]
    assert (completed["class_method"], completed["field_count"]) == ("dependent-type", 1)
    fields = """template<class T, int N> struct Data { T a[N]; };
template<class T> struct Box { Data<T, 2> data; mutable int visits; };
template<class T> struct Late { T a[1]; };
Late<void> *pending;
int main(){const Box<int> b{{{20,21}},0}; return b.data.a[0]+b.data.a[1]+ ++b.visits;}
"""
    sample = submit(job(fields, observe=["semantics"]))
    assert sample["execution"]["return"]["decimal"] == "42"
    formed = [e for e in validate_semantics(sample) if e["kind"] == "template.class.complete"]
    assert [(e["template"], e["class_method"], e["field_count"]) for e in formed] == [
        ("Box", "dependent-type", 2), ("Data", "dependent-type", 1)]
    replay(sample)
    bad = submit(job(fields.replace("Data<T, 2>", "Data<T, 0>"), operation="check",
                     observe=["semantics"]))
    failures = [e for e in validate_semantics(bad) if e["kind"] == "template.class.complete"]
    assert [e["template"] for e in failures] == ["Box", "Data"]
    assert all(e["outcome"] == "failed" and e["class_method"] == "dependent-type" and
               e["reason"]["code"] == "E.type.array" for e in failures)
    replay(bad)
    assert any(e["outcome"] == "substituted" for e in by_kind("template.alias"))
    forward = next(e for e in by_kind("template.function") if e["template"] == "twice")
    demand = [e for e in by_kind("template.body") if e["entity_id"] == forward["id"]]
    assert [e["outcome"] for e in demand] == ["deferred", "instantiated"]
    assert events[demand[-1]["parent"] - 1]["kind"] == "template.rebind"
    assert any(e["outcome"] == "cached" and e["template"] == "read"
               for e in by_kind("template.function"))
    assert any(e.get("cached") for e in by_kind("constraint.concept"))
    assert any(e.get("skipped") == 1 for e in by_kind("constraint.any"))
    assert any(e["outcome"] == "substitution-failed" and "reason" in e
               for e in by_kind("constraint.requires"))
    assert any(e.get("subsumes") and e.get("reverse_subsumes") is False
               for e in by_kind("constraint.order"))
    checked = submit(dict(request, operation="check"))
    assert checked["semantics"] == run["semantics"]
    arity = """template<class T> struct Trap { static_assert(sizeof(T) == 0); };
template<class T> requires (sizeof(Trap<T>) > 0) int pick(T, int, int);
template<class T> requires (sizeof(Trap<T>) > 0) int pick(T);
template<class T> requires (sizeof(T) > 8) int pick(T, int);
int pick(int n, int extra) { return n + extra; }
int main() { return pick(40, 2); }
"""
    selected = submit(job(arity, observe=["semantics", "overloads"], overload_name="pick"))
    assert selected["execution"]["return"]["decimal"] == "42"
    trace = validate_semantics(selected)
    failures = {e["rejection"] for e in trace if e["kind"] == "template.function"
                and e["template"] == "pick" and "rejection" in e}
    assert failures == {"too-few-arguments", "too-many-arguments", "constraints"}
    assert not any(e.get("template") == "Trap" for e in trace)
    assert {e["reason"] for e in selected["overloads"]["events"] if "reason" in e} == failures
    replay(selected)
    for bound in (0, 1, 2, forward["id"], demand[-1]["id"], len(events) - 1, len(events)):
        limited = submit(dict(request, limits={"trace_events": bound}))
        assert validate_semantics(limited) == events[:bound]
        assert limited["semantics"]["truncated"] == (bound < len(events))
        assert limited["evidence"]["trace_truncated"] == (bound < len(events))
        assert limited["execution"] == plain["execution"]
    failed = submit(job("template<class T> int f(T){static_assert(sizeof(T)==0);return 0;}\n"
                        "int main(){return f(0);}", operation="check", observe=["semantics"]))
    event = next(e for e in validate_semantics(failed) if e["kind"] == "template.body")
    assert event["outcome"] == "failed" and event["reason"]["code"] == "E.static_assert"
    assert event["reason"]["location"]["line"] == 1 and event["location"]["line"] == 2
    replay(failed)
    partial = submit(job((ROOT / "examples/specializations.cpp").read_text(),
                         observe=["semantics", "specializations", "overloads"]))
    assert partial["execution"]["return"]["decimal"] == "42"
    assert {e["selection"] for e in validate_semantics(partial) if "selection" in e} == {
        "primary", "partial"}
    assert partial["specializations"]["events"][1]["outcome"] == "substitution-failed"
    assert any(e.get("class_method") == "dependent-type" and e.get("selection") == "partial"
               for e in validate_semantics(partial))
    same = "template<class T> struct Box { T value; };\n"
    paired = job(same + "Box<int> left;", operation="check", observe=["semantics"])
    paired["project"]["roots"].append("peer.cpp")
    paired["project"]["files"].append(dict(path="peer.cpp", utf8=same + "Box<int> right;"))
    units = validate_semantics(submit(paired))
    boxes = [e for e in units if e["kind"] == "template.class.name"]
    assert {e["unit"] for e in boxes} == {1, 2}
    assert len({e["entity_id"] for e in boxes}) == 2


def conversion_tests():
    def conversions(report):
        return [e for e in validate_semantics(report) if e["kind"] == "conversion.implicit"]

    def kinds(e):
        return [step["kind"] for step in e["steps"]]

    source = (ROOT / "examples/conversions.cpp").read_text()
    request = job(source, observe=["semantics"])
    result = submit(request)
    replay(result)
    plain = submit(job(source))
    assert result["execution"] == plain["execution"]
    assert result["execution"]["return"]["decimal"] == "42"
    events = validate_semantics(result)
    assert all(e["outcome"] != "interrupted" for e in events)
    observed = conversions(result)
    assert all(e["outcome"] == "converted" and not e["unevaluated"] for e in observed)
    assert all(e["rule"] and all(step["rule"] for step in e["steps"]) for e in observed)
    contextual, = [e for e in observed if e["contextual_bool"]]
    assert contextual["target_type"] == "bool" and contextual["source_category"] == "lvalue"
    selected, = contextual["steps"]
    assert selected["kind"] == "conversion-function"
    assert selected["function"].endswith("operator bool")
    assert selected["declaration"]["line"] == 5
    outer, = [e for e in observed if e.get("source_type") == "Number" and e["target_type"] == "int"]
    assert kinds(outer) == ["conversion-function"]
    nested, = [e for e in observed if e.get("parent") == outer["id"] and "integral-promotion" in kinds(e)]
    assert nested["source_type"] == "short" and nested["target_type"] == "int"
    assert any(kinds(e) == ["qualification"] for e in observed)
    assert any(kinds(e) == ["materialization", "reference-binding"] for e in observed)
    checked = submit(dict(request, operation="check"))
    assert checked["semantics"] == result["semantics"]
    for count in (0, 1, outer["id"], nested["id"], len(events)):
        short = submit(dict(request, limits={"trace_events": count}))
        assert short["execution"] == plain["execution"]
        assert validate_semantics(short) == events[:count]
        assert short["semantics"]["truncated"] == (count < len(events))

    source = """#define PASS(x) x
struct A { int x; };
struct Base { int y; };
struct D : A, Base {};
struct Int { Int(int); };
struct Bits { unsigned int field: 3; };
int f(int) noexcept;
int f(double);
int add(int) noexcept;
void test(int n, int* p, float x, D* d, Bits bits) {
  const int* cp = p;
  void* vp = p;
  bool b = p;
  long l = PASS(n);
  unsigned char c = 12;
  double y = x;
  float z = y;
  double t = n;
  int v = y;
  int* np = nullptr;
  int Base::* mp = nullptr;
  int D::* dp = mp;
  int array[3] = {};
  const int* q = array;
  Base* base = d;
  Int i = n;
  const unsigned int& ref = bits.field;
  int (*selected)(int) = f;
  int (*fn)(int) = add;
  int (*ptr)(int) = [](int x) { return x; };
  int explicit_only = static_cast<int>(y);
}
"""
    details = submit(job(source, operation="check", observe=["semantics"]))
    assert not details["diagnostics"]
    events = conversions(details)
    assert all(e["outcome"] == "converted" for e in events)

    def line(fragment):
        n, = [i for i, text in enumerate(source.splitlines(), 1) if fragment in text]
        return [e for e in events if e["location"]["line"] == n]

    for fragment, expected in [
        ("cp =", ["lvalue-to-rvalue", "qualification"]),
        ("vp =", ["lvalue-to-rvalue", "pointer-to-void"]),
        ("b =", ["lvalue-to-rvalue", "boolean"]),
        ("y = x", ["lvalue-to-rvalue", "floating-promotion"]),
        ("z = y", ["lvalue-to-rvalue", "floating-conversion"]),
        ("t = n", ["lvalue-to-rvalue", "floating-integral"]),
        ("v = y", ["lvalue-to-rvalue", "floating-integral"]),
        ("np =", ["null-pointer"]), ("mp =", ["null-member-pointer"]),
        ("dp =", ["lvalue-to-rvalue", "member-pointer"]),
        ("q =", ["array-to-pointer", "qualification"]),
        ("Int i =", ["converting-constructor"]),
        ("ref =", ["bit-field-copy", "materialization", "reference-binding"]),
        ("(*fn)", ["function-to-pointer", "function-pointer"]),
        ("(*ptr)", ["lambda-to-pointer"]),
    ]:
        assert any(kinds(e) == expected for e in line(fragment)), (fragment, line(fragment))
    assert not line("explicit_only")
    assert line("c = 12")[0]["folded"]
    assert line("base = d")[0]["steps"][-1]["offset"] == 4
    assert line("(*selected)")[0]["steps"][0]["kind"] == "overload-selection"
    macro, = line("l = PASS")
    assert "integral-conversion" in kinds(macro)
    assert "span" in macro["location"]
    replay(details)

    trial = """void accept(int);
template<class T> concept Accepts = requires(T x) { accept(x); };
template<class T> requires Accepts<T>
int twice(T x){return x+x;}
static_assert(Accepts<short> && !Accepts<void*>);
using S = decltype(accept(short(2)));
int main() {return twice(short(21));}
"""
    request = job(trial, observe=["semantics"])
    instantiated = submit(request)
    assert instantiated["execution"] == submit(job(trial))["execution"]
    events = validate_semantics(instantiated)
    selected, inspected, first, second = conversions(instantiated)
    assert selected["unevaluated"] and selected["tentative"]
    assert events[selected["parent"] - 1]["kind"] == "constraint.requires"
    assert inspected["unevaluated"] and not inspected["tentative"]
    assert kinds(inspected) == ["integral-promotion"]
    for operand in (first, second):
        assert not operand["unevaluated"] and not operand["tentative"]
        assert kinds(operand) == ["lvalue-to-rvalue", "integral-promotion"]
        assert events[operand["parent"] - 1]["kind"] == "template.body"
    replay(instantiated)

    for source, code in [("int* p = 1;", "E.type.conversion"),
                         ("const int n = 0; int& r = n;", "E.type.reference")]:
        request = job(source, operation="check", observe=["semantics"])
        rejected = submit(request)
        assert rejected["translation"]["status"] == "rejected"
        event, = [e for e in conversions(rejected) if e["outcome"] == "failed"]
        assert event["reason"]["code"] == rejected["diagnostics"][0]["code"] == code
        assert event["reason"]["location"]["span"]["file"] == "m.cpp"
        assert submit(job(source, operation="check"))["diagnostics"] == rejected["diagnostics"]
        replay(rejected)


def scalar_initialization():
    source = """int main() {
  decltype(nullptr) n;
  bool a(n);
  bool b{nullptr};
  if (nullptr) return 0;
  short s = 42;
  int c = {s};
  return a || b ? 0 : c;
}
"""
    for edition in ("c++20", "c++23", "c++26"):
        request = job(source, observe=["semantics"], profile={"edition": edition})
        traced = submit(request)
        assert traced["execution"]["return"]["decimal"] == "42"
        assert traced["execution"] == submit(dict(request, observe=[]))["execution"]
        rows = [e for e in validate_semantics(traced) if e["kind"] == "conversion.implicit"]
        direct, braces, condition = [e for e in rows if any(
            step["kind"] == "null-to-bool" for step in e["steps"])]
        assert direct["initialization"] == "direct"
        assert braces["initialization"] == "direct-list"
        assert condition["contextual_bool"] and "initialization" not in condition
        assert all(row["steps"][-1]["rule"] == "dcl.init" for row in (direct, braces, condition))
        assert any(e.get("initialization") == "copy-list" for e in rows)
        replay(traced)
    for source, code, mode in [
        ("bool b = {nullptr};", "E.type.conversion", "copy-list"),
        ("struct N { operator int*() const; }; bool b{N{}};", "E.init.narrowing", "copy-list"),
        ("struct B {}; struct D : B {}; B* f(volatile D* p){return p;}",
         "E.type.conversion", None),
    ]:
        failed = submit(job(source, operation="check", observe=["semantics"]))
        assert failed["diagnostics"][0]["code"] == code
        rows = [e for e in validate_semantics(failed) if e["kind"] == "conversion.implicit"]
        assert rows[-1]["outcome"] == "failed" and rows[-1]["reason"]["code"] == code
        assert rows[-1].get("initialization") == mode
        assert all(step["kind"] != "derived-to-base" for e in rows for step in e["steps"])
        replay(failed)


def probe_events():
    # A complete function parameter-clause may never form. A valid
    # template-id encountered on the way survives in the class cache.
    for source in ["""template<class T> struct Box { int n; };
int main() {
  int n = 42;
  return (Box<int>{n}.n);
}
""", """int narrow(int n){return n;}
int main() {
  short n = 42;
  return (decltype(narrow(n))(n));
}
"""]:
        request = job(source, observe=["semantics"])
        traced = submit(request)
        plain = submit(job(source))
        assert not traced["diagnostics"]
        assert traced["execution"] == plain["execution"]
        assert traced["execution"]["return"]["decimal"] == "42"
        events = validate_semantics(traced)
        if "Box" in source:
            first, defined, layout, reused = events
            assert layout["kind"] == "layout.class" and layout["parent"] == defined["id"]
            assert layout["tentative"] and layout["previous"] == defined["id"]
            assert reused["previous"] == layout["id"]
            assert first["outcome"] == "pending" and defined["outcome"] == "complete"
            assert first["tentative"] and defined["tentative"]
            assert not reused["tentative"] and reused["outcome"] == "cached"
            assert first["entity_id"] == defined["entity_id"] == reused["entity_id"]
        else:
            initial, trial, repeated = events
            assert not initial["tentative"] and trial["tentative"] and not repeated["tentative"]
            assert trial["kind"] == repeated["kind"] == "conversion.implicit"
            assert trial["unevaluated"] and repeated["unevaluated"]
            assert trial["location"] == repeated["location"]
        replay(traced)
        for limit in (0, 1, 2):
            short = submit(dict(request, limits={"trace_events": limit}))
            assert validate_semantics(short) == events[:limit] and short["semantics"]["truncated"]
            assert short["execution"] == plain["execution"]


def template_bindings():
    source = """template<class T, class U = T, int N = 21>
int value(T x) { return U(x) + N; }
int main() { return value(0) + value<int, int, 21>(0); }
"""
    request = job(source, observe=["semantics"])
    result = submit(request)
    replay(result)
    assert result["execution"]["return"]["decimal"] == "42"
    events = validate_semantics(result)
    a, b = [e for e in events if e["kind"] == "template.function" and e["template"] == "value"]
    assert a["entity_id"] == b["entity_id"] and b["outcome"] == "cached"
    assert a["binding_count"] == b["binding_count"] == 3
    assert [item["origin"] for item in a["bindings"]] == ["deduced", "default", "default"]
    assert [item["origin"] for item in b["bindings"]] == ["explicit"] * 3
    assert [item["kind"] for item in a["bindings"]] == ["type", "type", "value"]
    assert [item["parameter"] for item in a["bindings"]] == ["T", "U", "N"]
    for i, (x, y) in enumerate(zip(a["bindings"], b["bindings"])):
        assert x["argument"] == y["argument"] and x["position"] == y["position"] == i
        assert ("default_site" in x) == (i != 0) and "default_site" not in y
    assert a["bindings"][1]["default_site"]["span"]["begin"] == source.index("T, int N")
    assert a["bindings"][2]["default_site"]["span"]["begin"] == source.index("21")
    assert submit(dict(request, observe=[]))["execution"] == result["execution"]
    compact = submit(dict(request, limits={"trace_events": a["id"]}))
    assert validate_semantics(compact) == events[:a["id"]]
    packed = submit(job("template<class... T> int count(T...) { return sizeof...(T); }\n"
                        "int main() { return count<int>(1, 2L); }", observe=["semantics"]))
    assert packed["execution"]["return"]["decimal"] == "2"
    event = next(e for e in validate_semantics(packed) if e["kind"] == "template.function")
    item, = event["bindings"]
    assert item["origin"] == "pack" and item["elements"] == 2 and item["explicit_elements"] == 1
    assert "argument" not in item
    limits = ", ".join(f"class T{i} = int" for i in range(40))
    many = submit(job(f"template<{limits}> int many() {{ return 42; }}\n"
                      "int main() { return many<>(); }", observe=["semantics"]))
    assert many["execution"]["return"]["decimal"] == "42"
    event = next(e for e in validate_semantics(many) if e["kind"] == "template.function")
    assert event["binding_count"] == 40 and len(event["bindings"]) == 32
    assert event["bindings"][-1]["position"] == 31


def declarator_events():
    source = ("namespace other { template<int> int value() { return 0; } }\n"
              "using namespace other;\n"
              "template<int> int value() { return 42; }\n"
              "template int value<0>();")
    for edition in ("20", "23", "26"):
        request = job(source, operation="check", profile={"edition": edition}, observe=["semantics"])
        report = submit(request)
        replay(report)
        events = validate_semantics(report)
        entry, = [e for e in events if e["kind"] == "lookup.declarator"]
        assert not entry["qualified"] and entry["location"]["line"] == 4
        assert entry["outcome"] == "found" and entry["found_templates"] == 2
        assert entry["path_count"] == 2 and entry["paths"] == ["value", "other::value"]
        if edition == "20":
            assert report["diagnostics"][0]["code"] == "E.template.specialization"
            assert entry["rule"] == "basic.lookup.unqual" and entry["lookup"] == "unqualified"
            assert entry["candidate_count"] == 2 and not entry["excluded"]
        else:
            assert not report["diagnostics"]
            assert entry["rule"] == "dcl.meaning" and entry["lookup"] == "nominable"
            assert entry["candidate_count"] == entry["excluded_count"] == 1
            skipped, = entry["excluded"]
            assert skipped["name"] == "other::value" and skipped["reason"] == "not-nominable"
            assert skipped["location"]["line"] == 1
        limited = submit(dict(request, limits={"trace_events": 1}))
        assert limited["semantics"]["events"] == events[:1] and limited["semantics"]["truncated"]

    mixed = ("namespace N { inline namespace O { template<class T> void f(T) {} }\n"
             "namespace P { template<class> int f; } using P::f; }\n"
             "template void N::f(int);")
    fail = submit(job(mixed, operation="check", observe=["semantics"]))
    assert fail["diagnostics"][0]["code"] == "E.lookup.ambiguous"
    event, = [e for e in validate_semantics(fail) if e["kind"] == "lookup.declarator"]
    assert event["qualified"] and event["outcome"] == "ambiguous"

    # Many viable templates can be removed by one target-scope filter.
    many = "".join(f"namespace V{i} {{ template<int> void f() {{}} }} using namespace V{i};\n"
                   for i in range(40)) + "template<int> void f() {} template void f<0>();"
    large = submit(job(many, operation="check", profile={"edition": "23"}, observe=["semantics"]))
    assert not large["diagnostics"]
    event, = [e for e in validate_semantics(large) if e["kind"] == "lookup.declarator"]
    assert event["path_count"] == event["found_templates"] == 41
    assert event["excluded_count"] == 40 and len(event["excluded"]) == len(event["paths"]) == 32


def layout_events():
    request = json.loads(subprocess.check_output(
        [sys.executable, "scripts/request.py", "--trace-semantics", "examples/layout.cpp"], cwd=ROOT))
    report = submit(request)
    events = validate_semantics(report)
    assert report["execution"] == submit(dict(request, observe=[]))["execution"]
    assert report["execution"]["return"]["decimal"] == "42"
    empty, packet, closure = [e for e in events if e["kind"] == "layout.class"]
    assert empty["size"] == 1 and not empty["slots"] and not empty["slot_count"]
    assert packet["layout_origin"] == "definition" and packet["target_type"] == "Packet"
    assert packet["alignment"] == packet["size"] == packet["requested_alignment"] == 16
    base, kind, pad, data, zero, ready, values = packet["slots"]
    assert packet["slot_count"] == 7 and base["role"] == "base"
    assert base["offset"] == data["offset"] == 0
    assert kind["bit_group"] == data["bit_group"] == pad["bit_group"] != ready["bit_group"]
    assert [s["bit_shift"] for s in (kind, pad, data, ready)] == [0, 3, 5, 0]
    assert zero["role"] == pad["role"] == "unnamed-bit-field"
    assert not zero["bytes"] and not zero["bit_width"] and "bit_group" not in zero
    assert ready["offset"] == 4 and values["offset"] == values["bytes"] == 8
    assert closure["layout_origin"] == "lambda" and closure["slots"][0]["role"] == "capture"
    assert closure["slots"][0]["name"] == "p" and closure["size"] == 8
    replay(report)
    for count in (0, 1, packet["id"], closure["id"]):
        short = submit(dict(request, limits={"trace_events": count}))
        assert validate_semantics(short) == events[:count]
        assert short["execution"] == report["execution"]

    source = """struct Root { int n; };
struct V : virtual Root { virtual void f(); unsigned : 3; unsigned value : 3; };
union Choice { int n; long long other; };
struct Big { """ + "".join(f"int n{i};" for i in range(41)) + " };"
    result = submit(job(source, observe=["semantics"], operation="check"))
    assert not result["diagnostics"]
    by_type = {e["target_type"]: e for e in validate_semantics(result) if e["kind"] == "layout.class"}
    v = by_type["V"]
    base, unnamed, named = v["slots"]
    assert v["table_count"] and base["role"] == "virtual-base"
    assert 0 < base["link_offset"] < base["offset"] == v["base_size"]
    assert named["offset"] == unnamed["offset"] == 8
    assert named["bit_group"] == unnamed["bit_group"]
    choice = by_type["Choice"]
    assert choice["class_key"] == "union" and {s["offset"] for s in choice["slots"]} == {0}
    big = by_type["Big"]
    assert big["slot_count"] == 41 and len(big["slots"]) == 32 and big["size"] == 164
    assert not result["semantics"]["truncated"]

    # Import the declaration table without including the producer's source.
    with tempfile.TemporaryDirectory() as folder:
        root = Path(folder)
        (root / "wire.cppm").write_text("export module wire;\n"
                                        "export struct Row { char tag; int data[2]; };")
        cmd = [driver.absolute(), "--target=vm", "-std=c++23", "--precompile",
               "--module-semantic-only", "wire.cppm", "-o", "wire.cfmi"]
        subprocess.run(cmd, check=True, cwd=folder, capture_output=True, timeout=30)
        image = (root / "wire.cfmi").read_text()
    request = job("import wire;\nint main(){return 30 + sizeof(Row);}",
                  profile={"edition": "c++23"}, observe=["semantics"])
    project = request["project"]
    project["module_paths"] = ["interfaces"]
    project["files"].append({"path": "interfaces/wire.cfmi", "utf8": image})
    result = submit(request)
    assert result["execution"]["return"]["decimal"] == "42"
    layout, = [e for e in validate_semantics(result) if e["kind"] == "layout.class"]
    assert layout["layout_origin"] == "module"
    assert layout["location"]["file"] == "wire.cppm" and layout["slots"][1]["offset"] == 4
    replay(result)


def evaluation_events():
    example = "examples/evaluation.cpp"
    request = json.loads(subprocess.check_output(
        [sys.executable, "scripts/request.py", "--trace-semantics", example], cwd=ROOT))
    report = submit(request)
    assert not report["diagnostics"] and report["execution"]["return"]["decimal"] == "42"
    assert report["execution"] == submit(dict(request, observe=[]))["execution"]
    assert report["semantics"] == submit(dict(request, operation="check"))["semantics"]
    replay(report)
    events = validate_semantics(report)
    image = next(e for e in events if e.get("object") == "answer"
                 and e["kind"] == "constant.initialize")
    assert image["required"] and image["method"] == "vm" and image["outcome"] == "initialized"
    assert image["bytes"] == 4 and image["relocations"] == 0
    assert 9 <= image["max_depth"] <= image["call_count"] == len(image["calls"])
    assert all(0 < c["step"] <= c["return_step"] <= image["vm_steps"] for c in image["calls"])
    assert any("sum" in c["function"] and c["depth"] > 1 for c in image["calls"])
    assert any(e.get("result_bits") == "1" and e.get("required") for e in events)
    for limit in (0, 1, image["id"], len(events) - 1, len(events)):
        limited = submit(dict(request, limits={"trace_events": limit}))
        assert validate_semantics(limited) == events[:limit]
        assert limited["semantics"]["truncated"] == (limit < len(events))
        assert limited["execution"] == report["execution"]

    def trace(source, year=23, operation="check"):
        request = job(source, profile={"edition": f"c++{year}"}, operation=operation,
                      observe=["semantics"])
        traced = submit(request)
        plain = submit(dict(request, observe=[]))
        assert traced["diagnostics"] == plain["diagnostics"]
        assert traced.get("execution") == plain.get("execution")
        return traced, [e for e in validate_semantics(traced) if e["kind"].startswith("constant.")]

    deep, log = trace("""constexpr int sum(int n){return n ? n + sum(n-1) : 0;}
constexpr int n = sum(42);
static_assert(n == 903);
""")
    assert not deep["diagnostics"]
    value = next(e for e in log if e.get("result_bits") == "903")
    assert value["method"] == "vm" and value["call_count"] == value["max_depth"] == 43
    assert value["vm_dependencies"] == "direct"
    assert len(value["calls"]) == 32 and not deep["semantics"]["truncated"]
    first = value["calls"][0]
    assert first["location"]["line"] == 2 and first["depth"] == 1
    assert value["calls"][-1]["return_step"] < first["return_step"]

    for year in (20, 23, 26):
        result, log = trace("""int data[4] = {};
constexpr int *p = &data[2];
constexpr unsigned long long all = 18446744073709551615ULL;
static_assert(all != 0);
""", year)
        assert not result["diagnostics"]
        assert any(e.get("symbol") and e["addend"] == "8" and "result_bits" not in e for e in log)
        assert any(e.get("result_bits") == "18446744073709551615" and e["method"] == "fold"
                   for e in log)
        table, uses = trace("""constexpr int offset(int n) { return n + 1; }
constexpr int apply(int (*op)(int), int x) { return op(x); }
constexpr int table[] = {3, 41};
constexpr int indexed(int i) { return table[i]; }
static_assert(apply(offset, indexed(1)) == 42);
""", year)
        assert not table["diagnostics"]
        assert any(e.get("vm_dependencies") == "translation-unit"
                   and e.get("result_bits") == "1" and e.get("required")
                   for e in uses)

    failed, log = trace("""constexpr int divide(int n) {return 1/n;}
constexpr int outer(int n) {return divide(n);}
constexpr int answer = outer(0);
""")
    assert failed["diagnostics"][0]["code"] == "E.constexpr"
    failure = next(e for e in log if e["outcome"] == "failed" and e.get("call_count") == 2)
    assert failure["required"] and failure["reason"]["location"]["line"] == 1
    assert failure["vm_dependencies"] == "direct"
    assert all("return_step" not in c for c in failure["calls"])
    assert failure["vm_steps"] >= failure["calls"][-1]["step"]
    replay(failed)

    dynamic, log = trace("""int runtime(){return 42;}
int value = runtime();
int main(){return value;}
""", operation="run")
    assert dynamic["execution"]["return"]["decimal"] == "42"
    assert any(not e["required"] and e["tentative"] and "reason" in e
               for e in log if e["outcome"] == "not-constant")

    bound, log = trace("int main(){int n = 0; constexpr int &ref = n; ref = 42; return n;}",
                       26, "run")
    assert bound["execution"]["return"]["decimal"] == "42"
    local = next(e for e in log if e["kind"] == "constant.binding")
    assert local["outcome"] == "bound" and "result_bits" not in local
    assert any(e["id"] == local["parent"] and e["outcome"] == "local-binding" for e in log)
    source = ROOT / "tests/conformance/cases/diagnostics/assert-message-offset.cpp"
    failed, log = trace(source.read_text(), 26)
    assert failed["diagnostics"][0]["code"] == "E.static_assert"
    assert any(e["kind"] == "constant.message" and e["bytes"] == 3 and e["vm_steps"] > 0
               and e["outcome"] == "evaluated" for e in log)


def reflection_events():
    # Exercise the same intrinsics as <meta> without spending thousands
    # of trace entries on the supporting headers.
    source = """namespace std::meta {
using info = decltype(^^::);
extern "C" {
consteval bool __cf_meta_pack_can_substitute(info, const info *, unsigned long);
consteval info __cf_meta_pack_substitute(info, const info *, unsigned long);
consteval info __cf_meta_pack_define_aggregate(info, const info *, unsigned long);
}
consteval bool can_substitute(info t, info x) {
  return __cf_meta_pack_can_substitute(t, &x, 1);
}
consteval info substitute(info t, info x) {
  return __cf_meta_pack_substitute(t, &x, 1);
}
consteval void define_aggregate(info t) {
  __cf_meta_pack_define_aggregate(t, nullptr, 0);
}
}
struct Item;
consteval { std::meta::define_aggregate(^^Item); }
template<class T> using Ref = T &;
template<class T> struct Box { T item; };
template<class T, class U = Box<T>> using Packet = U;
template<class T> requires (sizeof(T) > 0) using Checked = T;
static_assert(!std::meta::can_substitute(^^Ref, ^^void));
constexpr auto p = std::meta::substitute(^^Packet, ^^Item);
static_assert(p == ^^Packet<Item>);
static_assert(std::meta::can_substitute(^^Checked, ^^int));
template<int N> struct Sized { int values[N]; };
constexpr int width = 42;
static_assert(std::meta::can_substitute(^^Sized, ^^width));
template<class T> constexpr T probe(T value) { return value; }
static_assert(std::meta::can_substitute(^^probe, ^^int));
int main() { return 41 + sizeof(Item); }
"""
    request = job(source, profile={"edition": "c++26"}, observe=["semantics"])
    result = submit(request)
    assert result["execution"]["return"]["decimal"] == "42"
    events = validate_semantics(result)
    staged, published = [e for e in events if e["kind"] in {"reflection.inject", "reflection.publish"}]
    assert staged["kind"] == "reflection.inject" and staged["outcome"] == "staged"
    assert published["kind"] == "reflection.publish" and published["outcome"] == "published"
    assert published["previous"] == staged["id"]
    assert published["member_count"] == staged["member_count"] == 0
    assert published["size"] == published["alignment"] == 1
    layout = next(e for e in events if e.get("layout_origin") == "reflection")
    assert layout["parent"] == layout["previous"] == published["id"]
    assert layout["size"] == published["size"] and layout["slots"] == []
    assert published["location"] == staged["location"]
    block = next(e for e in events if e["kind"] == "constant.block")
    assert block["outcome"] == "evaluated" and block["required"]
    assert staged["parent"] == published["parent"] == block["id"]
    queries = [e for e in events if e["kind"] == "reflection.substitute"]
    failed, typed, constrained, value, function = queries
    assert failed["operation"] == "can_substitute" and failed["tentative"]
    assert failed["outcome"] == "substitution-failed"
    assert failed["reason"]["code"] == "E.type.reference"
    assert typed["operation"] == "substitute" and not typed["tentative"]
    assert typed["binding"] == "types" and typed["argument_count"] == 1
    assert typed["outcome"] == "substituted"
    line = source.splitlines()[typed["location"]["line"] - 1]
    assert "std::meta::substitute(^^Packet" in line
    assert any(e["kind"] == "template.alias" and e.get("parent") == typed["id"] and
               e["entity_id"] == typed["entity_id"] for e in events)
    assert any(e.get("entity_id") == typed["entity_id"] and e["outcome"] == "cached"
               for e in events)
    assert constrained["binding"] == "types" and constrained["tentative"]
    assert any(e["kind"] == "constraint.check" and e.get("parent") == constrained["id"]
               for e in events)
    assert value["binding"] == "arguments" and value["tentative"]
    assert value["argument_count"] == 1 and value["outcome"] == "substituted"
    assert function["binding"] == "types" and function["tentative"]
    selected, = [e for e in events if e.get("parent") == function["id"]
                 and e["kind"] == "template.function"]
    assert selected["entity_id"] == function["entity_id"] and selected["template"] == "probe"
    for limit in [1, 2, failed["id"], typed["id"], len(events)]:
        short = submit(dict(request, limits={"trace_events": limit}))
        assert validate_semantics(short) == events[:limit]
        assert short["execution"] == result["execution"]
        assert short["semantics"]["truncated"] == (limit < len(events))
    # A failed evaluation must never publish any staged definition.
    broken = source.replace("std::meta::define_aggregate(^^Item);",
                            "std::meta::define_aggregate(^^Item); " * 2)
    request["project"]["files"][0]["utf8"] = broken
    rejected = submit(request)
    assert rejected["diagnostics"] and "execution" not in rejected
    events = [e for e in validate_semantics(rejected) if e["kind"].startswith("reflection.")]
    assert [e["outcome"] for e in events] == ["staged", "failed"]
    assert events[1]["previous"] == events[0]["id"]
    failed_block = next(e for e in validate_semantics(rejected) if e["kind"] == "constant.block")
    assert failed_block["outcome"] == "failed" and failed_block["reason"]
    assert not any(e.get("layout_origin") == "reflection" for e in validate_semantics(rejected))

    # A reflected declaration is fixed even when a later overload has
    # the same name. Only the original participates, even on cache hits.
    bound = source.split("struct Item;")[0] + """template<int N, int M = N + 1>
constexpr int read() { return N + M + 1; }
constexpr auto chosen = ^^read;
template<int N> constexpr int read(int*) { return N; }
constexpr int count = 20;
static_assert(std::meta::can_substitute(chosen, ^^count));
constexpr auto r = std::meta::substitute(chosen, ^^count);
int main() { return [:r:](); }
"""
    request = job(bound, profile={"edition": "c++26"})
    plain = submit(request)
    observed = submit(dict(request, observe=["semantics"]))
    assert observed["execution"] == plain["execution"]
    assert observed["execution"]["return"]["decimal"] == "42"
    events = validate_semantics(observed)
    queries = [e for e in events if e["kind"] == "reflection.substitute"]
    assert [q["tentative"] for q in queries] == [True, False]
    assert queries[0]["entity_id"] == queries[1]["entity_id"]
    for q, outcome in zip(queries, ("declared", "cached")):
        assert q["outcome"] == "substituted" and q["binding"] == "arguments"
        nested, = [e for e in events if e.get("parent") == q["id"]
                   and e["kind"] == "template.function"]
        assert nested["entity_id"] == q["entity_id"] and nested["outcome"] == outcome
        assert nested["template"] == "read" and nested["explicit_arguments"] == 1
        assert [b["origin"] for b in nested["bindings"]] == ["explicit", "default"]
    for limit in (1, queries[1]["id"]):
        short = submit(dict(request, observe=["semantics"], limits={"trace_events": limit}))
        assert validate_semantics(short) == events[:limit]
        assert short["execution"] == plain["execution"]

    # Forming a nested definition is a hard error even in a probe.
    # Both diagnostics and locations are independent of trace limits.
    hard = source.split("struct Item;")[0] + """template<int N> struct Inner {
  static_assert(N != 42);
  using type = int;
};
template<int N> using Alias = typename Inner<N>::type;
constexpr int answer = 42;
static_assert(std::meta::can_substitute(^^Alias, ^^answer));
"""
    request = job(hard, operation="check", profile={"edition": "c++26"})
    rejected = submit(request)
    diag, = rejected["diagnostics"]
    assert diag["code"] == "E.static_assert"
    assert "static_assert(N" in hard.splitlines()[diag["location"]["line"] - 1]
    assert "can_substitute(^^Alias" in hard.splitlines()[diag["notes"][-1]["location"]["line"] - 1]
    traced = submit(dict(request, observe=["semantics"]))
    assert traced["diagnostics"] == rejected["diagnostics"]
    events = validate_semantics(traced)
    event, = [e for e in events if e["kind"] == "reflection.substitute"]
    assert event["outcome"] == "failed" and event["tentative"]
    assert event["reason"]["code"] == diag["code"]
    for limit in (1, event["id"], 100):
        short = submit(dict(request, observe=["semantics"], limits={"trace_events": limit}))
        assert short["diagnostics"] == rejected["diagnostics"]
        assert validate_semantics(short) == events[:limit]


def specialization_tests():
    packed = subprocess.check_output([sys.executable, "scripts/request.py", "--std", "future",
                                      "--trace-specializations", "examples/specializations.cpp"], cwd=ROOT)
    request = json.loads(packed)
    source = request["project"]["files"][0]["utf8"]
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
    failed = events[1]["last_substitution"]
    assert failed["method"] == "dependent-type" and failed["alias"] == "Discard"
    assert failed["arguments"] == 1 and "type" not in failed
    assert failed["location"]["span"]["begin"] == source.index("Discard<T")
    formed = events[4]["last_substitution"]
    assert formed["type"] == formed["expected_type"] == "void"
    chain = (source.replace("Discard<T &>", "Checked<T>")
             .replace("template <class T, class = void>",
                      "template<class T> using Ref = T &;\n"
                      "template<class T> using Checked = Discard<Ref<T>>;\n"
                      "template <class T, class = void>"))
    traced = submit(job(chain, observe=["specializations"]))
    assert traced["execution"]["return"]["decimal"] == "42"
    chain_events = traced["specializations"]["events"]
    bad = chain_events[1]
    assert bad["outcome"] == "substitution-failed"
    assert bad["reason"]["location"]["span"]["begin"] == chain.index("&")
    for event in (bad, chain_events[4]):
        expansion = event["last_substitution"]["expansions"]
        assert [e["alias"] for e in expansion] == ["Checked", "Discard", "Ref"]
        assert expansion[-1]["location"]["span"]["begin"] == chain.index("Ref<T>")
        assert expansion[-1]["definition"]["span"]["begin"] == chain.index("template<class T>")
        if event is bad:
            assert all("type" not in e for e in expansion)
        else:
            assert expansion[0]["type"] == expansion[1]["type"] == "void"
            assert expansion[-1]["type"] == "int&"
    replay(traced)
    aliases = ("template<class T> using R0 = T&;\n" +
               "".join(f"template<class T> using R{i} = R{i-1}<T>;\n" for i in range(1, 67)))
    deep = aliases + source.replace("Discard<T &>", "Discard<R66<T>>")
    limited = submit(job(deep, observe=["specializations"]))
    assert limited["execution"]["return"]["decimal"] == "42"
    entry = limited["specializations"]["events"][4]["last_substitution"]
    assert len(entry["expansions"]) == 64 and entry["expansions_truncated"]
    assert entry["type"] == "void"
    boxed = ("template<class T> struct Box;\n" +
             source.replace("Discard<T &>", "Discard<Box<T &>>"))
    bound = submit(job(boxed, observe=["specializations"]))
    assert bound["execution"]["return"]["decimal"] == "42"
    box_events = bound["specializations"]["events"]
    failed = box_events[1]["last_substitution"]["expansions"]
    assert failed[0]["alias"] == "Discard" and failed[1]["class"] == "Box"
    assert all("type" not in e for e in failed)
    formed = box_events[4]["last_substitution"]["expansions"]
    assert formed[1]["class"] == "Box" and formed[1]["type"] == "Box<int&>"
    replay(bound)
    defaulted = (source.replace("template <class...> using Discard",
                                "template<class X, class Y = X, class Z = Y &> using Discard")
                 .replace("Discard<T &>", "Discard<T>"))
    filled = submit(job(defaulted, observe=["specializations"]))
    assert filled["execution"]["return"]["decimal"] == "42"
    alternatives = filled["specializations"]["events"]
    for choice in (alternatives[1], alternatives[4]):
        use = choice["last_substitution"]
        assert use["method"] == "dependent-type" and use["arguments"] == 1
        step, = use["expansions"]
        assert step["alias"] == "Discard" and step["arguments"] == 1
        a, b = step["defaults"]
        assert [a["position"], b["position"]] == [2, 3]
        assert a["location"]["span"]["begin"] == defaulted.index("X, class Z")
        assert b["location"]["span"]["begin"] == defaulted.index("Y &")
        if choice is alternatives[1]:
            assert choice["outcome"] == "substitution-failed"
            assert choice["reason"]["location"]["span"]["begin"] == defaulted.index("&")
            assert a["type"] == "void" and b["failed"] and "type" not in step
        else:
            assert a["type"] == "int" and b["type"] == "int&"
            assert step["type"] == "void"
    replay(filled)
    constants = """template<int X, int Y = X * 2, int Z = 42 / Y> using Test = void;
template<int N, class = void> struct Check { static constexpr int value = 20; };
template<int N> struct Check<N, Test<N>> { static constexpr int value = 22; };
int main() { return Check<0>::value + Check<-1>::value; }
"""
    resolved = submit(job(constants, observe=["specializations"]))
    assert resolved["execution"]["return"]["decimal"] == "42"
    candidates = [e for e in resolved["specializations"]["events"] if "last_substitution" in e]
    bad, good = candidates
    for candidate in candidates:
        use = candidate["last_substitution"]
        assert use["method"] == "dependent-type" and use["alias"] == "Test"
        step, = use["expansions"]
        twice, divided = step["defaults"]
        assert [twice["position"], divided["position"]] == [2, 3]
        assert twice["location"]["span"]["begin"] == constants.index("*")
        assert divided["location"]["span"]["begin"] == constants.index("/")
        if candidate is bad:
            assert candidate["outcome"] == "substitution-failed"
            assert twice["value"] == "0" and divided["failed"]
            assert candidate["reason"]["code"] == "E.constexpr"
        else:
            assert twice["value"] == "-2" and divided["value"] == "-21"
            assert step["type"] == "void"
    replay(resolved)
    many = "template<class T" + "".join(f", class A{i} = T" for i in range(70))
    wide = defaulted.replace("template<class X, class Y = X, class Z = Y &>", many + ">")
    capped = submit(job(wide, operation="check", observe=["specializations"]))
    use = capped["specializations"]["events"][1]["last_substitution"]
    assert use["defaults_truncated"] and len(use["expansions"][0]["defaults"]) == 64
    nested = source.replace("Discard<T &>", "Discard<typename T::template Inner<int>>")
    deferred = submit(job(nested, operation="check", observe=["specializations"]))
    attempted = deferred["specializations"]["events"][1]
    assert attempted["outcome"] == "substitution-failed"
    assert attempted["last_substitution"]["method"] == "token-replay"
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


def lookup_tests():
    source = ("struct X {}; int pick(...){return 0;}\n"
              "template<class T> int call(T t){return pick(t);}\n"
              "int pick(X){return 42;}\n"
              "int main(){return call(X{});}")
    request = job(source, observe=["overloads"], overload_name="pick")
    result = submit(request)
    plain = submit(job(source))
    replay(result)
    assert plain["execution"] == result["execution"] and plain["diagnostics"] == result["diagnostics"]
    events = result["overloads"]["events"]
    begin, excluded, *candidates, end = events
    assert excluded["kind"] == "lookup.excluded" and excluded["search"] == "ordinary"
    assert excluded["reason"] == "declared-after-definition" and excluded["path"] == "pick"
    assert excluded["location"]["line"] == 3 and excluded["attempt"] == begin["id"]
    assert begin["definition_epoch"] < excluded["visible_from"] <= begin["instantiation_epoch"]
    assert excluded["definition_epoch"] == begin["definition_epoch"]
    assert all(row["kind"] == "overload.candidate" for row in candidates)
    winner = events[end["selected"] - 1]
    assert winner["added_by_adl"] and winner["entity_id"] == excluded["entity_id"]
    assert result["execution"]["return"]["decimal"] == "42"
    for limit in (0, 1, 2, len(events)):
        limited = submit(dict(request, limits={"trace_events": limit}))
        assert limited["overloads"]["events"] == events[:limit]
        assert limited["evidence"]["trace_truncated"] == (limit < len(events))
    introduced = ("namespace N {template<class T> int pick(T){return 0;}}\n"
                  "int pick(long){return 42;}\n"
                  "template<class T> int f(T x){return pick(x);}\n"
                  "using N::pick;\n"
                  "int main(){return f(0);}")
    using = submit(job(introduced, observe=["overloads"], overload_name="pick"))
    row = using["overloads"]["events"][1]
    assert row["kind"] == "lookup.excluded" and row["reason"] == "introduced-after-definition"
    assert row["template"] and row["location"]["line"] == 1 and row["introduced_at"]["line"] == 4
    assert using["execution"]["return"]["decimal"] == "42"
    concrete = ("namespace N {struct X {};} int pick(...){return 42;}\n"
                "template<class T> int f(T, N::X x){return pick(x);}\n"
                "namespace N {int pick(X){return 0;}} int main(){return f(0,N::X{});}")
    fixed = submit(job(concrete, observe=["overloads"], overload_name="pick"))
    row = fixed["overloads"]["events"][1]
    assert row["kind"] == "lookup.excluded" and row["search"] == "argument-dependent"
    assert row["path"] == "N::pick" and fixed["execution"]["return"]["decimal"] == "42"
    missing = ("template<class T> int f(T x){return late(x);}\n"
               "int late(int); int main(){return f(0);}")
    observed = submit(job(missing, operation="check", observe=["overloads"], overload_name="late"))
    unobserved = submit(job(missing, operation="check"))
    assert observed["diagnostics"] == unobserved["diagnostics"]
    assert observed["translation"]["status"] == "rejected"
    begin, excluded, end = observed["overloads"]["events"]
    assert excluded["kind"] == "lookup.excluded" and end["outcome"] == "not-found"
    replay(observed)


def definition_tests():
    first = "constexpr int n = 21;\ninline int read() { return n; }\n"
    request = job(first + "int peer(); int main(){ return peer() + read(); }")
    project = request["project"]
    project["roots"].append("peer.cpp")
    second = dict(path="peer.cpp", utf8=first + "int peer(){ return read(); }")
    project["files"].append(second)
    equal = submit(request)
    assert equal["execution"]["return"]["decimal"] == "42"
    replay(equal)
    for variant, rule in ((first.replace("21", "22"), "lookup"),
                          (first.replace("return n;", "return 21;"), "tokens")):
        second["utf8"] = variant + "int peer(){ return read(); }"
        for operation in ("check", "run"):
            conflict = submit(dict(request, operation=operation))
            assert conflict["translation"]["status"] == "rejected" and "execution" not in conflict
            error, = conflict["diagnostics"]
            assert error["code"] == "E.odr.ifndr." + rule
            assert error["behavior"] == "ill-formed-no-diagnostic-required"
            previous, = error["notes"]
            for item, name in ((error, "peer.cpp"), (previous, "m.cpp")):
                site = item["location"]
                assert site["file"] == name and site["line"] == 2
                assert site["span"]["file"] == name
            replay(conflict)

    # Preserve the use and definition spans across two released ASTs.
    variants = [
        ("using T = int;", "using T = long;", "inline T n = 0;", "type"),
        ("constexpr int n = 1;", "constexpr int n = 2;", "enum class E { k = n };", "value"),
        ("int f(int);", "int f(long);",
         "template<class T> int g(T t) { return f(t); }", "lookup"),
    ]
    for before, after, definition, rule in variants:
        project["files"][0]["utf8"] = before + "\n" + definition + "\n"
        second["utf8"] = after + "\n" + definition + "\n"
        if rule == "lookup":
            project["files"][0]["utf8"] += "int first(){return g(1);}"
            second["utf8"] += "int second(){return g(1);}"
        outcome = submit(dict(request, operation="check"))
        error, = outcome["diagnostics"]
        assert error["code"] == "E.odr.ifndr." + rule
        assert error["behavior"] == "ill-formed-no-diagnostic-required"
        assert error["location"]["span"]["file"] == "peer.cpp"
        previous, = error["notes"]
        assert previous["location"]["span"]["file"] == "m.cpp"
        assert previous["location"]["line"] == error["location"]["line"] == 2
        replay(outcome)

    # Compare the selected declarations as well as the two uses. Both
    # locations must survive release of the previous unit's AST.
    for case, rule, origin, earlier in [("ctor-base", "constructor", 5, 4),
                                       ("copy-member", "constructor", 6, 5),
                                       ("move-array", "constructor", 6, 5),
                                       ("assign-member", "assignment", 6, 5),
                                       ("assign-move-array", "assignment", 6, 5),
                                       ("assign-named", "assignment", 6, 5),
                                       ("template-default-type", "default", 2, 2),
                                       ("template-default-alias", "lookup", 2, 2),
                                       ("template-default-dependent", "lookup", 2, 2),
                                       ("id-class", "default", 1, 1),
                                       ("id-alias", "lookup", 2, 2),
                                       ("id-cached", "default", 1, 1),
                                       ("id-object", "default", 1, 1),
                                       ("id-enum", "default", 1, 1),
                                       ("id-concept", "lookup", 2, 2),
                                       ("id-variable", "lookup", 2, 2),
                                       ("id-renamed", "default", 1, 1),
                                       ("nested-type", "default", 1, 1),
                                       ("nested-chain", "default", 1, 1),
                                       ("nested-call", "default", 1, 1),
                                       ("nested-function", "default", 1, 1),
                                       ("nested-binding", "lookup", 2, 2),
                                       ("nested-sibling", "default", 3, 1),
                                       ("nested-dependent", "default", 1, 1),
                                       ("nested-value", "default", 1, 1),
                                       ("default-second", "default", 1, 1)]:
        base = ROOT / "tests/conformance/cases/diagnostics"
        right = (base / f"odr-{case}.cpp").read_text().split("*/\n", 1)[1]
        left = (base / f"units/odr-{case}.cc").read_text()
        for reverse in (False, True):
            project["files"][0]["utf8"], second["utf8"] = ((right, left) if reverse else (left, right))
            result = submit(dict(request, operation="check"))
            error, = result["diagnostics"]
            assert error["code"] == "E.odr.ifndr." + rule
            assert error["behavior"] == "ill-formed-no-diagnostic-required"
            previous, here, there = error["notes"]
            for item, file in [(error, "peer.cpp"), (previous, "m.cpp"),
                               (here, "peer.cpp"), (there, "m.cpp")]:
                loc = item["location"]
                assert loc["file"] == loc["span"]["file"] == file
            assert here["location"]["line"] == (earlier if reverse else origin)
            assert there["location"]["line"] == (origin if reverse else earlier)
            replay(result)


def project_includes():
    request = job("#include <order.h>\nint main(){return ORDER;}")
    project = request["project"]
    project.update(include=["user"], system_include=["sdk"], resources="res", after_include=["late"])
    for path, value in (("user", 1), ("sdk", 2), ("res/c++/include", 3), ("late", 4)):
        project["files"].append({"path": path + "/order.h", "utf8": f"#define ORDER {value}\n"})
    for name, value in (("include", 1), ("system_include", 2), ("resources", 3), ("after_include", 4)):
        result = submit(request)
        assert result["execution"]["return"]["decimal"] == str(value)
        replay(result)
        del project[name]
    for name in ("system_include", "after_include"):
        bad = deepcopy(request)
        bad["project"][name] = ["../outside"]
        assert submit(bad, "failed")["diagnostics"]

    with tempfile.TemporaryDirectory() as temp:
        root = Path(temp)
        (root / "m.cpp").write_text("#include <first.h>\n#include <last.h>\nint main(){return A+B;}\n")
        flags = ["-isystem", "a one", "-isystem", "b two", "-idirafter", "c three"]
        for directory, name, macro in [
                ("a one", "first.h", "A 40"),
                ("b two", "first.h", "A 30"),
                ("c three", "first.h", "A 20"),
                ("c three", "last.h", "B 2")]:
            path = Path(directory) / name
            (root / directory).mkdir(exist_ok=True)
            (root / path).write_text(f"#define {macro}\n")
            flags.extend(["--file", str(path)])
        packed = json.loads(subprocess.check_output(
            [sys.executable, ROOT / "scripts/request.py", *flags, "m.cpp"], cwd=root))
    assert packed["project"]["system_include"] == ["a one", "b two"]
    assert packed["project"]["after_include"] == ["c three"]
    result = submit(packed)
    assert result["execution"]["return"]["decimal"] == "42"
    replay(result)


def tests():
    caps = submit(dict(BASE, operation="capabilities"))["capabilities"]
    assert len(caps["profiles"]) == 4 and caps["revision"]
    assert "specializations" in caps["observations"]
    assert "overloads" in caps["observations"] and "semantics" in caps["observations"]
    assert caps["analysis"]["modes"] == ["record", "replay", "explore"]
    assert caps["analysis"]["models"] == ["scalar-call-order/1", "thread-schedules/1", "implicit-objects/1"]
    assert caps["analysis"]["max_elements"] == 5
    project_includes()
    object_set_tests(job, submit, replay)
    schedule_tests(job, submit, replay)
    library_schedules(submit)
    argument_orders()
    nested_orders()
    order_boundaries()
    object_events()
    unwind_tests(job, submit, replay)
    overload_tests()
    lookup_tests()
    definition_tests()
    proposal_tests()
    assert caps["experiments"]["resolutions"][0]["id"] == "CWG3189-20260519"
    resolution_tests()
    semantic_tests()
    conversion_tests()
    probe_events()
    scalar_initialization()
    template_bindings()
    declarator_events()
    layout_events()
    evaluation_events()
    reflection_events()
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
