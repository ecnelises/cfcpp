"""Candidate element lifetimes are hypotheses about a union array assignment."""
from copy import deepcopy
import json
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
MODEL = "implicit-objects/1"


def object_set_tests(job, submit, replay):
    def request(source, year=26, **options):
        mode = options.pop("mode", "explore")
        if mode == "explore":
            options.setdefault("max_paths", 16)
        return job(source, profile={"edition": f"c++{year}"}, observe=["lifetime"],
                   analysis={"mode": mode, "model": MODEL, **options})

    def observed(query):
        result = submit(query)
        assert not result["evidence"]["exhaustive"]
        analysis = result["analysis"]
        assert analysis["model"] == MODEL and not analysis["sites"]
        paths = analysis["paths"]
        assert result["evidence"]["paths"] == len(paths)
        summary = analysis["interpretations"]
        assert summary["max_elements"] == 5 and summary["scope"] == "union-array-assignment"
        assert sum(summary[k] for k in ("returned", "undefined", "erroneous", "other")) == len(paths)
        chosen = paths[summary["selected_path"]]
        assert result["execution"] == chosen["execution"]
        assert result["diagnostics"] == chosen["diagnostics"]
        assert int(analysis["steps"]) == sum(int(p["execution"]["steps"]) for p in paths)
        for path in paths:
            assert len(path["choices"]) == len(path["creation"]["locations"])
            for i, choice in enumerate(path["choices"], 1):
                assert choice["occurrence"] == i and choice["thread"] > 0 and choice["step"] > 0
                op = choice.get("operation", "union-array")
                assert choice["element_type"]
                if op == "union-array":
                    assert 2 <= choice["elements"] <= 5
                    assert choice["assigned"] in choice["created"]
                else:
                    assert op in ("allocation", "byte-copy")
                    assert choice["elements"] == 1 and choice["assigned"] == 0
                    assert choice["created"] in ([], [0])
                assert choice["created"] == sorted(set(choice["created"]))
        replay(result)
        return result

    sample = "examples/implicit-objects.cpp"
    source = (ROOT / sample).read_text()
    command = [sys.executable, "scripts/request.py", "--std", "c++26",
               "--implicit-objects", "--trace-lifetime"]
    generated = json.loads(subprocess.check_output([*command, "--explore", "2", sample], cwd=ROOT))
    example = observed(generated)
    first, second = example["analysis"]["paths"]
    assert first["assessment"] == "rejected-candidate"
    assert first["diagnostics"][0]["code"] == "E.vm.ub.lifetime"
    assert second["execution"]["return"]["decimal"] == "42"
    assert example["analysis"]["witnessed_violations"] == 0
    assert example["analysis"]["modeled_orders_exhausted"]
    assert example["analysis"]["interpretations"]["selected_path"] == 1
    decision = first["choices"][0]
    assert decision["site"] == "Storage.data" and decision["element_type"] == "int"
    assert decision["assigned"] == 0 and decision["created"] == [0]
    assert second["choices"][0]["created"] == [0, 1]
    site = first["creation"]["locations"][0]
    assert site["file"] == site["span"]["file"] == sample and site["line"] == 8
    for flags in [[], ["--quantum", "32", "--record-choices"],
                  ["--thread-schedules", "--record-choices"]]:
        invalid = subprocess.run([*command, *flags, sample], cwd=ROOT, capture_output=True)
        assert invalid.returncode and not invalid.stdout
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder) / "objects.json"
        path.write_text(json.dumps(second["choices"]))
        again = json.loads(subprocess.check_output(
            [*command, "--replay-choices", path, sample], cwd=ROOT))
        assert observed(again)["analysis"]["paths"] == [second]

    for year in [20, 23, 26]:
        recorded = observed(request(source, year, mode="record"))
        plain = submit(job(source, profile={"edition": f"c++{year}"}, observe=["lifetime"]))
        for key in ["execution", "diagnostics", "lifetime"]:
            assert plain[key] == recorded[key]
        full = observed(request(source, year))
        analysis = full["analysis"]
        paths = analysis["paths"]
        assert len(paths) == 2 and paths[0] == recorded["analysis"]["paths"][0]
        summary = analysis["interpretations"]
        assert summary["selected_path"] == (1 if year == 26 else 0)
        assert summary["returned"] == summary["undefined"] == 1
        assert summary["rule"] == ("intro.object" if year == 20 else "basic.memobj")
        assert summary["member_rule"] == ("class.union" if year == 20 else "class.union.general")
        assert full["execution"]["return"]["decimal"] == "42"
        for path in paths:
            repeated = observed(request(source, year, mode="replay", choices=path["choices"]))
            assert repeated["analysis"]["paths"] == [path]

    # The lifetime log must describe the selected returning path.
    tracked = source.replace(" + *second;", " + *__builtin_launder(second);")
    result = observed(request(tracked))
    events = result["lifetime"]["events"]
    assert len(events) == 1 and events[0]["kind"] == "pointer.launder"
    assert not observed(request(tracked, mode="record"))["lifetime"]["events"]
    limited = submit(dict(request(tracked), limits={"trace_events": 0}))
    assert limited["lifetime"]["truncated"] and limited["evidence"]["trace_truncated"]
    assert limited["execution"] == result["execution"]

    # Extra lifetime starts do not initialize a previously unwritten value.
    reading = source.replace("  *second = 41;", "")
    result = observed(request(reading))
    paths = result["analysis"]["paths"]
    assert [p["assessment"] for p in paths] == ["rejected-candidate", "erroneous-candidate"]
    assert paths[1]["diagnostics"][0]["code"] == "E.vm.erroneous.uninitialized"
    summary = result["analysis"]["interpretations"]
    assert summary["undefined"] == summary["erroneous"] == 1 and summary["returned"] == 0
    assert summary["selected_path"] == 0

    widest = """union U { int k; int a[5]; };
int main() { U u{.k=1}; u.a[2]=42; return u.a[2]; }"""
    full = observed(request(widest))["analysis"]
    expected = [[i for i in range(5) if mask & (1 << i)] for mask in range(32) if mask & 4]
    assert [p["choices"][0]["created"] for p in full["paths"]] == expected
    assert full["modeled_orders_exhausted"] and full["remaining_branches"] == 0
    assert full["interpretations"]["returned"] == 16
    limited = observed(request(widest, max_paths=3))["analysis"]
    assert limited["paths"] == full["paths"][:3]
    assert limited["limits_hit"] == ["path-bound"] and limited["remaining_branches"] == 13
    reverse = observed(request(widest, 23))["analysis"]
    assert [p["choices"][0]["created"] for p in reverse["paths"]] == expected[::-1]

    repeated = """union U { int k; int a[2]; };
int main() {
  U u{.k=1};
  for(int i=0;i<2;++i) { u.k=2; u.a[i]=42; u.a[i]=42; }
  return u.a[1];
}"""
    full = observed(request(repeated))["analysis"]
    assert len(full["paths"]) == 4 and full["interpretations"]["returned"] == 4
    for path in full["paths"]:
        x, y = path["choices"]
        assert x["site"] == y["site"] and x["step"] < y["step"]
        assert x["assigned"] == 0 and y["assigned"] == 1
    bounded = observed(request(repeated, max_choices=1))["analysis"]
    assert bounded["limits_hit"] == ["choice-bound"] and bounded["unrecorded"] == "2"
    assert all(p["unrecorded"] == "1" for p in bounded["paths"])
    assert not bounded["modeled_orders_exhausted"]

    # Exits from different candidates can reach different later choices.
    branch = source.replace("  return value.data", "  value.other=0; value.data[0]=1; return value.data")
    branch = branch.replace("+ *second;", "+ 41;")
    paths = observed(request(branch))["analysis"]["paths"]
    assert [len(p["choices"]) for p in paths] == [1, 2, 2]

    # Exclude array classes, large sets, already active members and
    # explicit array starts from scalar implicit-creation enumeration.
    for code, reason in [(widest.replace("[5]", "[6]"), "element-bound"),
                         ("""struct A { int n; }; union U { int k; A a[2]; };
int main(){ U u{.k=1}; u.a[0].n=42; return u.a[0].n; }""", "element-type")]:
        report = observed(request(code))["analysis"]
        path = report["paths"][0]
        assert not path["choices"] and path["assessment"] == "incomplete"
        assert report["limits_hit"] == [reason] and not report["modeled_orders_exhausted"]
        assert path["creation"]["oversize" if reason == "element-bound" else "unsupported"] == "1"
    for code in [widest.replace(".k=1", ".a={0}"),
                 widest.replace("u.a[2]=42;", "__builtin_cfcpp_start_lifetime(u.a); u.a[2]=42;"),
                 widest.replace("a[5]", "a[1]").replace("a[2]", "a[0]")]:
        report = observed(request(code))["analysis"]
        assert report["modeled_orders_exhausted"] and not report["limits_hit"]
        assert len(report["paths"]) == 1 and not report["paths"][0]["choices"]
    wrong = deepcopy(second["choices"])
    for changes in [dict(site="other.data"), dict(assigned=1),
                    dict(step=decision["step"] + 1), dict(thread=2),
                    dict(elements=3), dict(element_type="float")]:
        modified = [dict(wrong[0], **changes)]
        error = submit(request(source, mode="replay", choices=modified), "failed")
        assert error["diagnostics"][0]["code"] == "E.analysis.replay"
    for edits in [dict(created=[]), dict(created=[1]), dict(created=[0, 0]),
                  dict(created=[1, 0]), dict(created=[0, -1]), dict(created=[0, 2]),
                  dict(elements=6), dict(assigned=2), dict(order="left-first")]:
        invalid = submit(request(source, mode="replay", choices=[dict(wrong[0], **edits)]), "failed")
        assert invalid["diagnostics"][0]["code"] in ("E.request", "E.analysis.options")
    for decisions in [[], [wrong[0], dict(wrong[0], occurrence=2)]]:
        error = submit(request(source, mode="replay", choices=decisions), "failed")
        assert error["diagnostics"][0]["code"] == "E.analysis.replay"
    submit(request(source, quantum=4), "failed")

    # Allocation and raw byte copies add binary implicit-creation choices.
    malloc_src = """extern "C" void *malloc(unsigned long);
extern "C" void free(void *);
int main() {
  int *p = static_cast<int *>(malloc(sizeof(int)));
  *p = 42;
  int r = *p;
  free(p);
  return r;
}"""
    alloc_res = observed(request(malloc_src))["analysis"]
    assert alloc_res["modeled_orders_exhausted"] and not alloc_res["limits_hit"]
    assert len(alloc_res["paths"]) == 2
    p0, p1 = alloc_res["paths"]
    assert p0["choices"][0]["operation"] == "allocation"
    assert p0["choices"][0]["site"] == "allocation:malloc"
    assert p0["choices"][0]["created"] == [0]
    assert p0["execution"]["return"]["decimal"] == "42"
    assert p1["choices"][0]["created"] == []
    assert p1["assessment"] == "rejected-candidate"
    assert p1["diagnostics"][0]["code"] == "E.vm.ub.lifetime"
    for path in alloc_res["paths"]:
        repeated = observed(request(malloc_src, mode="replay", choices=path["choices"]))
        assert repeated["analysis"]["paths"] == [path]
    mismatch = submit(request(malloc_src, mode="replay",
                              choices=[dict(p0["choices"][0], operation="byte-copy")]),
                      "failed")
    assert mismatch["diagnostics"][0]["code"] == "E.analysis.replay"

    copy_src = """extern "C" void *malloc(unsigned long);
extern "C" void free(void *);
extern "C" void *memcpy(void *, const void *, unsigned long);
int main() {
  int src = 42;
  int *p = static_cast<int *>(malloc(sizeof(int)));
  memcpy(p, &src, sizeof(int));
  int r = *p;
  free(p);
  return r;
}"""
    copy_res = observed(request(copy_src))["analysis"]
    assert copy_res["modeled_orders_exhausted"] and not copy_res["limits_hit"]
    assert len(copy_res["paths"]) == 4
    expected_pairs = [([0], [0]), ([0], []), ([], [0]), ([], [])]
    assert [(p["choices"][0]["created"], p["choices"][1]["created"])
            for p in copy_res["paths"]] == expected_pairs
    assert [p["choices"][1]["operation"] for p in copy_res["paths"]] == ["byte-copy"] * 4
    assert [p["assessment"] for p in copy_res["paths"]] == [
        "no-violation-observed", "rejected-candidate",
        "no-violation-observed", "rejected-candidate"]
    for path in copy_res["paths"]:
        repeated = observed(request(copy_src, mode="replay", choices=path["choices"]))
        assert repeated["analysis"]["paths"] == [path]

    oversize_alloc = malloc_src.replace("sizeof(int)", "128")
    over = observed(request(oversize_alloc))["analysis"]
    assert not over["paths"][0]["choices"]
    assert over["paths"][0]["assessment"] == "incomplete"
    assert over["limits_hit"] == ["element-bound"]
    assert not over["modeled_orders_exhausted"]
    assert over["paths"][0]["creation"]["oversize"] == "1"
