"""Small deterministic scheduling trees shared by the C and CLI protocol tests."""
from copy import deepcopy
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

PRELUDE = """using Id = unsigned long;
extern "C" int pthread_create(Id*, const void*, void* (*)(void*), void*);
extern "C" int pthread_join(Id, void**);
extern "C" int pthread_detach(Id);
extern "C" int sched_yield();
"""
MODEL = "thread-schedules/1"


def program(child, parent="", result="shared", globals_="int shared;", before="",
            after="pthread_join(id, nullptr);"):
    return PRELUDE + f"""{globals_}
void* work(void* arg) {{
  {child}
  return nullptr;
}}
int main() {{
  Id id;
  {before}
  pthread_create(&id, nullptr, work, nullptr);
  {parent}
  {after}
  return {result};
}}
"""


def library_schedules(submit):
    """Verify the bundled headers, parser, scheduler and both transports together."""
    root = Path(__file__).resolve().parents[1]
    sample = "tests/conformance/cases/library/atomic-message-fence.cpp"
    command = [sys.executable, "scripts/request.py", "--stdlib", "--thread-schedules",
               "--quantum", "4096"]
    packed = subprocess.check_output([*command, "--explore", "2", sample], cwd=root)
    request = json.loads(packed)
    assert request["analysis"] == {"mode": "explore", "model": MODEL, "quantum": 4096,
                                   "max_paths": 2}
    result = submit(request)["analysis"]
    assert len(result["paths"]) == 2
    for path in result["paths"]:
        assert path["assessment"] == "no-violation-observed"
        assert path["execution"]["return"]["decimal"] == "42"
    recorded = result["paths"][-1]
    with TemporaryDirectory() as work:
        choices = Path(work) / "choices.json"
        choices.write_text(json.dumps(recorded["choices"]))
        packed = subprocess.check_output([*command, "--replay-choices", choices, sample], cwd=root)
        assert submit(json.loads(packed))["analysis"]["paths"] == [recorded]

    packed = subprocess.check_output([*command, "--explore", "2", "--std", "c++23",
                                      "--defect-policy=as-written", "examples/lifetime-race.cpp"],
                                     cwd=root)
    earlier = json.loads(packed)
    assert earlier["profile"] == {"edition": "c++23", "defect_policy": "as-written"}
    legacy = submit(earlier)["analysis"]
    assert legacy["conflict_rule"] == "n4950" and legacy["witnessed_violations"] == 0
    earlier["profile"]["defect_policy"] = "implementation"
    current = submit(earlier)["analysis"]
    assert current["conflict_rule"] == "CWG1953-20241108"
    assert current["witnessed_violations"] == 2

    # This variant deliberately races. Only execute it in the checked VM.
    source = next(f for f in request["project"]["files"] if f["path"] == sample)
    source["utf8"] = source["utf8"].replace("atomic_thread_fence", "atomic_signal_fence")
    result = submit(request)["analysis"]
    assert result["witnessed_violations"] == 2
    for path in result["paths"]:
        race = path["scheduling"]["race"]
        assert race["first"]["location"]["file"] == sample
        assert race["second"]["location"]["file"] == sample
        assert race["first"]["write"] and not race["second"]["write"]

    for flags in (["--thread-schedules"], ["--quantum", "2", "--record-choices"],
                  ["--thread-schedules", "--quantum", "0", "--record-choices"]):
        rejected = subprocess.run([sys.executable, "scripts/request.py", *flags, sample],
                                  cwd=root, capture_output=True, timeout=10)
        assert rejected.returncode == 2 and b"error:" in rejected.stderr


def atomic_order_tests(explore):
    # Exercise CFIR with and without explicit orders. The first schedule
    # always checks the initial value, the second reads the published value.
    def message(child, parent, synchronized=True):
        source = program(child, parent, "n", "int shared, ready;")
        explore(source, [1, 42 if synchronized else None])

    store = "__builtin_cfcpp_atomic(store, &ready, 1, 3);"
    relaxed = store.replace("1, 3", "1, 0")
    load = "int n = __builtin_cfcpp_atomic(load, &ready, 2) ? shared : 1;"
    poll = "int n = __builtin_cfcpp_atomic(load, &ready, 0);"
    sent = "shared = 42; " + store
    message(sent, load)
    message(sent, load.replace("ready, 2", "ready, 1"))  # consume as acquire
    message("shared = 42; " + relaxed, load, False)
    message(sent, load.replace("ready, 2", "ready, 0"), False)
    # A store to the same address (also by the same thread) interrupts
    # the release sequence. A relaxed RMW continues it.
    message(sent + relaxed, load, False)
    message(sent + "__builtin_cfcpp_atomic(exchange, &ready, 2, 0);", load)
    cas = "__builtin_cfcpp_atomic(compare, &ready, &old, 2, 0, 0)"
    message(sent + "int old = 1; " + cas + ";", load)
    message(sent + "int old = 0; " + cas + ";", load)
    for expected, condition in [(1, ""), (0, "!")]:
        for success, failure in [(4, 0), (4, 2), (3, 0)]:
            rmw = cas.replace("2, 0, 0", f"2, {success}, {failure}")
            ordered = success == 4 if expected else failure == 2
            message(sent, f"int old = {expected}; int n = {condition}{rmw} ? shared : 1;",
                    ordered)

    release = "__builtin_cfcpp_atomic(fence, 3);"
    acquire = "__builtin_cfcpp_atomic(fence, 2);"
    writer = "shared = 42; " + release + relaxed
    reader = poll + acquire + " n = n ? shared : 1;"
    message(writer, reader)
    message(writer, load)
    message(sent, reader)
    message(writer.replace("fence", "signal_fence"), reader, False)
    message(writer, reader.replace("fence", "signal_fence"), False)
    message(release + "shared = 42; " + relaxed, reader, False)
    message("shared = 42; " + relaxed + release, reader, False)
    message(writer, acquire + poll + " n = n ? shared : 1;", False)
    # Fences on their own cannot publish a non-atomic object.
    explore(program("shared = 42; " + release, acquire + "int n = shared;", "n"),
            [None, None])
    # A subsequent write belongs to a later epoch than the published value.
    message(sent + " shared = 42;", load, False)


def runtime_schedules(explore, run):
    memory = """extern "C" void* memset(void*, int, unsigned long);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void* memmove(void*, const void*, unsigned long);
extern "C" int memcmp(const void*, const void*, unsigned long);
extern "C" unsigned long strlen(const char*);
char data[8], other[8];"""

    def effects(path):
        race = path["scheduling"]["race"]
        return [race["first"], race["second"]]

    for name, call, write in [
            ("memset", "memset(data, 0, 3);", True),
            ("memcpy", "memcpy(other, data, 3);", False),
            ("memcpy", "memcpy(data, other, 3);", True),
            ("memmove", "memmove(data + 2, data, 3);", False),
            ("memcmp", "(void)memcmp(other, data, 3);", False),
            ("strlen", "(void)strlen(data);", False)]:
        paths = explore(program(call, "data[0] = 1;", "42", memory), [None, None])
        for path in paths:
            access, = [a for a in effects(path) if a["thread"] == 2]
            assert access["service"] == name and access["write"] == write
            assert access["bytes"] == ("1" if name == "strlen" else "3")
            assert "lifetime" not in access and not access["atomic"]
    # No conflict on an empty range, after the range, past a terminator
    # or between reads. A call through a pointer keeps its original site.
    for child, parent in [("memset(data, 1, 0);", "data[0] = 1;"),
                          ("memset(data, 1, 3);", "data[3] = 1;"),
                          ("(void)strlen(data);", "data[1] = 1;"),
                          ("memcpy(other, data, 4);", "(void)strlen(data);")]:
        explore(program(child, parent, "42", memory), [42, 42])
    paths = explore(program("auto fn = &memset; fn(data, 1, 3);",
                            "data[2] = 1;", "42", memory), [None, None])
    for path in paths:
        access, = [a for a in effects(path) if a["thread"] == 2]
        assert access["operation"] == "indirect" and access["service"] == "memset"

    # [intro.races] A placement new can start a lifetime without
    # modifying any bits. The two transitions themselves conflict.
    cells = """void* operator new(decltype(sizeof(0)), void*) noexcept;
struct Cell { int n; }; Cell cells[2]{{42}, {0}};"""
    start = "::new (&cells[0]) Cell;"
    paths = explore(program(start, start, "42", cells), [None, None])
    for path in paths:
        for entry in effects(path):
            assert entry["service"] == "__cf_placement"
            assert entry["lifetime"] == "begin" and entry["bytes"] == "4"
    # Compare the same two decisions against the original draft wording
    # and the November 2024 correction. N5050 already has the correction.
    for year, draft in ((20, "n4861"), (23, "n4950"), (26, "n5050")):
        for policy in ("implementation", "as-written"):
            active = year == 26 or policy == "implementation"
            profile = {"edition": f"c++{year}", "defect_policy": policy}
            rule = draft if policy == "as-written" or year == 26 else "CWG1953-20241108"
            source = program(start, start, "42", cells)
            result = run(source, profile=profile)
            analysis = result["analysis"]
            assert analysis["conflict_rule"] == result["manifest"]["profile"]["conflict_rule"] == rule
            assert analysis["lifetime_conflicts"] == active
            assert analysis["witnessed_violations"] == (2 if active else 0)
            for index, path in enumerate(analysis["paths"]):
                if not active:
                    assert path["execution"]["return"]["decimal"] == "42"
                else:
                    assert path["diagnostics"][0]["code"] == "E.vm.ub.data-race"
                assert path["choices"] == paths[index]["choices"]
                replay = run(source, "replay", profile=profile, choices=path["choices"])
                assert replay["analysis"]["paths"] == [path]
            plain = run(program("shared = 1;", "shared = 2;"), profile=profile)
            assert plain["analysis"]["witnessed_violations"] == 2
    explore(program(start, "::new (&cells[1]) Cell;", "42", cells), [42, 42])
    explore(program(start, result="42", globals_=cells, after="pthread_join(id,nullptr); " + start),
            [42, 42])
    destroy = program("cells[0].~Cell();", "int n = cells[0].n; (void)n;", "42", cells)
    read_first, destroy_first = run(destroy)["analysis"]["paths"]
    effect = effects(read_first)[1]
    assert effect["service"] == "__cf_object_end" and effect["lifetime"] == "end"
    assert destroy_first["diagnostics"][0]["code"] == "E.vm.ub.lifetime"
    for path in (read_first, destroy_first):
        assert run(destroy, "replay", choices=path["choices"])["analysis"]["paths"] == [path]

    # The join result belongs to thread 1 even when a blocked join
    # completes on thread 2. Thread 3 performs an unordered store.
    join = program("if(arg) shared = arg;",
                   "Id other; pthread_create(&other, nullptr, work, &shared);"
                   "pthread_join(id, &shared);", "42", "void *shared;",
                   after="pthread_join(other, nullptr);")
    tree = run(join)["analysis"]
    assert tree["modeled_orders_exhausted"] and len(tree["paths"]) >= 3
    for path in tree["paths"]:
        a, b = sorted(effects(path), key=lambda v: v["thread"])
        assert a["thread"] == 1 and b["thread"] == 3
        assert a["service"] == "pthread_join" and a["bytes"] == "8"
        assert run(join, "replay", choices=path["choices"])["analysis"]["paths"] == [path]


def schedule_tests(job, submit, replay):
    def run(source, mode="explore", status="completed", profile=None, **options):
        if mode == "explore":
            options.setdefault("max_paths", 16)
        request = job(source, analysis=dict(options, model=MODEL, mode=mode))
        if profile is not None:
            request["profile"] = profile
        result = submit(request, status)
        if status != "completed":
            return result
        assert result["translation"]["status"] == "accepted", result["diagnostics"]
        report = result["analysis"]
        assert report["model"] == MODEL and report["mode"] == mode
        assert report["quantum"] == options.get("quantum", 256)
        assert report["atomic_model"] == "cfir-memory-orders/1"
        assert not report["sites"] and not report["excluded_sites"]
        assert not result["evidence"]["exhaustive"]
        assert report["paths"][0]["execution"] == result["execution"]
        for path in report["paths"]:
            choices = path["choices"]
            assert len(choices) == len(path["scheduling"]["switch_locations"])
            for ordinal, change in enumerate(choices, 1):
                assert change["occurrence"] == ordinal
                assert change["thread"] in change["runnable"]
                assert len(set(change["runnable"])) == len(change["runnable"]) >= 2
        return result

    def explore(source, expected):
        outcome = run(source)
        assert outcome == run(source)
        report = outcome["analysis"]
        assert not report["remaining_branches"] and report["modeled_orders_exhausted"]
        paths = report["paths"]
        assert len(paths) == len(expected), paths
        for path, value in zip(paths, expected):
            repeat = run(source, "replay", choices=path["choices"])
            assert repeat["analysis"]["paths"] == [path]
            assert not repeat["analysis"]["modeled_orders_exhausted"]
            if value is None:
                assert path["assessment"] == "witnessed-violation"
                assert path["execution"]["behavior"] == "undefined"
                error, = path["diagnostics"]
                assert error["code"] == "E.vm.ub.data-race", error
                conflict = path["scheduling"]["race"]
                a, b = conflict["first"], conflict["second"]
                assert a["thread"] != b["thread"] and a["step"] < b["step"]
                assert a["write"] or b["write"]
                assert not (a["atomic"] and b["atomic"])
                assert conflict["rule"] == "intro.races"
                assert int(a["epoch"]) > int(conflict["visible_epoch"])
                for access in (a, b):
                    start = int(access["address"])
                    assert start <= int(conflict["overlap"]) < start + int(access["bytes"])
                    assert access["location"]["span"]["file"] == "m.cpp"
                assert error["location"] == b["location"]
                assert error["notes"][0]["location"] == a["location"]
            else:
                assert path["assessment"] == "no-violation-observed", path
                assert path["execution"]["return"]["decimal"] == str(value)
                assert "race" not in path["scheduling"]
                assert "limit" not in path["scheduling"]
                assert path["scheduling"]["threads_finished"] == path["scheduling"]["threads_created"]
        assert report["witnessed_violations"] == expected.count(None)
        return paths

    # Successful join establishes visibility whether the child already
    # finished, or the parent actually blocked in the VM.
    joined = program("shared += 2;", before="shared = 40;")
    paths = explore(joined, [42, 42])
    for chosen, path in enumerate(paths, 1):
        switch, = path["choices"]
        assert switch["site"] == "create" and switch["from"] == 1
        assert switch["runnable"] == [1, 2] and switch["thread"] == chosen
    assert run(joined, "record")["analysis"]["paths"] == paths[:1]
    assert run(joined, max_paths=1)["analysis"]["limits_hit"] == ["path-bound"]
    assert "analysis" not in submit(job(joined))

    raced = program("shared = 41;", "shared = 42;")
    witnesses = explore(raced, [None, None])
    assert [p["scheduling"]["race"]["first"]["thread"] for p in witnesses] == [1, 2]
    replay(run(raced))
    explore(program("int n = shared; (void)n;", "shared = 42;"), [None, None])
    # A read after our own write must not erase its epoch.
    explore(program("int n = shared; (void)n;", "shared = 42; int n = shared; (void)n;"),
            [None, None])
    explore(program("int n = shared; (void)n;", "int m = shared; (void)m;", before="shared = 42;"),
            [42, 42])
    explore(program("data[0] = 40;", "data[1] = 2;", "data[0]+data[1]", "int data[2];"),
            [42, 42])
    explore(program("shared = 2;", "shared = 42;", globals_="thread_local int shared;"),
            [42, 42])
    # Check overlap of differently sized operations on the same storage.
    explore(program("reinterpret_cast<unsigned char*>(&shared)[1] = 1;", "shared = 2;"),
            [None, None])

    store = "__builtin_cfcpp_atomic(store, &shared, 41);"
    atomic = program(store, store.replace("41", "42"))
    explore(atomic, [41, 42])
    explore(program(store, "shared = 42;"), [None, None])
    publish = program("shared = 42; __builtin_cfcpp_atomic(store, &ready, 1);",
                      "int n = __builtin_cfcpp_atomic(load, &ready) ? shared : 1;",
                      "n", "int shared, ready;")
    explore(publish, [1, 42])
    atomic_order_tests(explore)
    runtime_schedules(explore, run)

    # Nested join merges the grandchild's clock before the child's
    # increment. Every route back to the parent must propagate both.
    nested = program("""
    if (!arg) {
      Id other;
      pthread_create(&other, nullptr, work, &other);
      pthread_join(other, nullptr);
      shared += 2;
    } else shared = 40;
    """)
    explore(nested, [42] * 9)

    # Three runnable threads branch once per selection, never once per
    # permutation. A blocking join and a finished child change the set.
    both = program("__builtin_cfcpp_atomic(store, &shared, arg ? 40 : 2);",
                   "Id other; pthread_create(&other, nullptr, work, &other);",
                   after="pthread_join(id, nullptr); pthread_join(other, nullptr);")
    tree = explore(both, [40, 40, 2, 40, 40, 2, 2, 40, 40])
    assert tree[0]["choices"][1]["runnable"] == [1, 2, 3]
    assert {c["site"] for p in tree for c in p["choices"]} == {"create", "join", "finish"}
    for bound in (1, 3, 7):
        partial = run(both, max_paths=bound)["analysis"]
        assert partial["paths"] == tree[:bound] and partial["remaining_branches"]
        assert partial["limits_hit"] == ["path-bound"]
    sleep = program("struct T{long sec,nano;} t{0,1}; nanosleep(&t,nullptr);",
                    "sched_yield();", "42", 'extern "C" int nanosleep(const void*, void*);')
    sleeping = explore(sleep, [42] * 6)
    assert any(c["site"] == "sleep" for p in sleeping for c in p["choices"])

    copy = program("x = y;", "x.a[2] = 7;", "42", "struct S{int a[10];}; S x,y;")
    paths = explore(copy, [None, None])
    assert paths[0]["scheduling"]["race"]["second"]["operation"] == "copy"
    bits = program("data.x = 1;", "data.y = 1;", "1", "struct S{unsigned x:1,y:1;}; S data;")
    paths = explore(bits, [None, None])
    assert paths[0]["scheduling"]["race"]["second"]["operation"] == "store_bits"

    # [intro.memory] A nonzero-width sequence spans allocation units,
    # different underlying types and intervening unnamed bit-fields.
    for members in ("unsigned x:8, y:8;", "unsigned x:32, y:32;",
                    "unsigned char x:6; unsigned :3; unsigned y:6;"):
        fields = "struct S{" + members + "}; S data;"
        paths = explore(program("data.x = 1;", "data.y = 1;", "42", fields), [None, None])
        first = paths[0]["scheduling"]["race"]
        assert first["first"]["address"] == first["second"]["address"]
        assert int(first["first"]["bytes"]) > 1
    for members in ("unsigned x:8, :0, y:8;", "unsigned x:8; char pad; unsigned y:8;"):
        fields = "struct S{" + members + "}; S data;"
        explore(program("data.x = 40;", "data.y = 2;", "data.x + data.y", fields), [42, 42])
    fields = "struct S{unsigned x:32, y:32, :0, z:32;}; S data;"
    # Both arms use the same width and shift. The chosen declaration
    # still controls which adjacent fields share the memory location.
    explore(program("(arg ? data.x : data.z) = 1;", "data.y = 42;", "data.y", fields), [42, 42])
    explore(program("(arg ? data.z : data.x) = 1;", "data.y = 42;", "data.y", fields), [None, None])
    fields = "struct S{unsigned x:8,y:8;}; S data[2];"
    explore(program("data[0].x = 40;", "data[1].y = 2;", "data[0].x + data[1].y", fields),
            [42, 42])

    # Returning from main with an unfinished detached thread is only
    # a prefix. A completed detached thread does not synchronize a read.
    detached = program("shared = 42;", result="1", after="pthread_detach(id);")
    report = run(detached)["analysis"]
    assert report["limits_hit"] == ["unfinished-threads"]
    early, finished = report["paths"]
    assert early["scheduling"]["limit"] == "unfinished-threads"
    assert early["assessment"] == "incomplete"
    assert finished["assessment"] == "no-violation-observed"
    assert not report["modeled_orders_exhausted"]
    unjoined = program("shared = 42;", after="pthread_detach(id);")
    report = run(unjoined)["analysis"]
    assert report["paths"][1]["scheduling"]["race"]["first"]["thread"] == 2

    # Resource exhaustion must never be reported as a clean execution.
    large = program("x = y;", result="42", globals_="struct S{char data[32769];}; S x,y;")
    many = program("", result="42").replace("Id id;", "for(int n=0;n<128;++n){ Id id;")
    many = many.replace("return 42;", "} return 42;")
    addresses = program("for(int i=0;i<4097;++i) __builtin_cfcpp_atomic(store, &a[i], 1);",
                        result="42", globals_="unsigned char a[4097];")
    for source, reason in [(large, "byte-bound"), (many, "thread-bound"),
                           (addresses, "atomic-bound")]:
        limited = run(source, "record", quantum=4096)["analysis"]
        path, = limited["paths"]
        assert reason in limited["limits_hit"] and path["scheduling"]["limit"] == reason
        assert path["assessment"] == "incomplete" and not limited["modeled_orders_exhausted"]
        assert path["execution"]["return"]["decimal"] == "42"
    assert run(large)["analysis"]["limits_hit"] == ["byte-bound"]
    assert run(joined, "record", quantum=1, max_choices=1)["analysis"]["unrecorded"] != "0"
    exhausted = submit(job(joined, limits={"vm_steps": 1},
                           analysis={"mode": "explore", "model": MODEL}), "limit")
    limited = exhausted["analysis"]
    assert limited["paths"][0]["assessment"] == "resource-limit"
    assert not limited["modeled_orders_exhausted"]

    yielded = program(store, "sched_yield(); " + store.replace("41", "42"))
    paths = explore(yielded, [42, 41, 42])
    assert paths[0]["choices"][1]["site"] == "yield"
    assert paths[0]["choices"][1]["runnable"] == [2, 1]
    limited = run(yielded, max_choices=1)["analysis"]
    assert limited["limits_hit"] == ["choice-bound"] and limited["unrecorded"] == "1"
    assert not limited["modeled_orders_exhausted"]
    short = run(yielded, "replay", "failed", max_choices=1, choices=limited["paths"][0]["choices"])
    assert short["diagnostics"][0]["code"] == "E.analysis.replay"
    small = run(joined, "record", quantum=1, max_choices=3)["analysis"]
    assert any(c["site"] == "quantum" for c in small["paths"][0]["choices"])
    assert small["limits_hit"] == ["choice-bound"]

    original = paths[0]["choices"]
    for field, replacement in [("from", 2), ("runnable", [2, 1]), ("site", "wait"),
                               ("step", original[0]["step"] + 1)]:
        changed = deepcopy(original)
        changed[0][field] = replacement
        result = run(yielded, "replay", "failed", choices=changed)
        assert result["diagnostics"][0]["code"] == "E.analysis.replay"
    for choices in (original[:1], original):
        source = yielded if len(choices) == 1 else joined
        result = run(source, "replay", "failed", choices=choices)
        assert result["diagnostics"][0]["code"] == "E.analysis.replay"
    for field, replacement in [("thread", 3), ("runnable", [1, 1]), ("occurrence", 2),
                               ("order", "left-first"), ("runnable", list(range(1, 130)))]:
        changed = deepcopy(original)
        changed[0][field] = replacement
        run(yielded, "replay", "failed", choices=changed)
    for quantum in (0, 4097):
        run(joined, "record", "failed", quantum=quantum)
    for config in ({"mode": "record", "model": "unknown"}, {"mode": "record", "quantum": 1},
                   {"mode": "replay", "choices": original}):
        submit(job(joined, analysis=config), "failed")
