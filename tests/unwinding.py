"""Check observable exception propagation, including nested and retained objects."""
import json
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]


def check_events(log):
    previous = {}
    root = {}
    events = []
    for index, row in enumerate(log["events"], 1):
        if not row["kind"].startswith("exception."):
            continue
        assert row["id"] == index and row["phase"] == "vm"
        assert row["function"] and row["rule"] and row["depth"] > 0
        assert row["thread"] > 0 and int(row["step"]) > 0
        key = row["exception_id"]
        if row["kind"] == "exception.throw":
            assert key == index and key not in root
            root[key] = row["type"]
        assert root[key] == row["type"]
        assert row.get("cause") == previous.get(key)
        previous[key] = index
        events.append(row)
    return events


def actions(events):
    return [e["kind"].removeprefix("exception.") for e in events]


def unwind_tests(job, submit, replay):
    def observed(request):
        report = submit(request)
        plain = submit(dict(request, observe=[]))
        assert report["diagnostics"] == plain["diagnostics"]
        assert report["execution"] == plain["execution"]
        assert report.get("analysis") == plain.get("analysis")
        if not report["diagnostics"]:
            assert report["execution"]["return"]["decimal"] == "42"
        replay(report)
        return report

    request = json.loads(subprocess.check_output(
        [sys.executable, "scripts/request.py", "--trace-lifetime", "examples/unwind.cpp"], cwd=ROOT))
    result = observed(request)
    events = check_events(result["lifetime"])
    assert actions(events) == ["throw", "unwind", "dispatch", "catch", "rethrow", "leave",
                               "unwind", "propagate", "dispatch", "catch", "leave", "release"]
    assert {e["type"] for e in events} == {"int"}
    assert {e["exception_id"] for e in events} == {events[0]["id"]}
    assert len({e["step"] for e in events}) == len(events)
    inner, outer = (e for e in events if e["kind"] == "exception.unwind")
    assert inner["storage"] != outer["storage"]
    assert inner["target_type"] == outer["target_type"] == "Guard"
    assert [events[i]["target_type"] for i in (3, 9)] == ["int&", "int"]
    assert events[0]["location"]["line"] == 12
    log = result["lifetime"]["events"]
    for count in [0, 1, events[4]["id"], len(log) - 1, len(log)]:
        limited = submit(dict(request, limits={"trace_events": count}))
        assert limited["execution"] == result["execution"]
        assert limited["lifetime"]["events"] == log[:count]
        assert limited["lifetime"]["truncated"] == (count < len(log))
        assert limited["evidence"]["trace_truncated"] == (count < len(log))

    # Unwinding a stack can enter another handler before reaching the
    # original one. A cleanup must retain its original exception ID.
    nested = """int count;
struct Guard {
  ~Guard() { try {throw 2L;} catch(long n){count += n;} }
};
int main(){
  try { Guard g; throw 40; }
  catch(int n){return n+count;}
  return 0;
}"""
    result = observed(job(nested, observe=["lifetime"]))
    events = check_events(result["lifetime"])
    throws = [e for e in events if e["kind"] == "exception.throw"]
    assert [e["type"] for e in throws] == ["int", "long"]
    first, second = (e["id"] for e in throws)
    assert actions([e for e in events if e["exception_id"] == first]) == [
        "throw", "unwind", "dispatch", "catch", "leave", "release"]
    assert actions([e for e in events if e["exception_id"] == second]) == [
        "throw", "dispatch", "catch", "leave", "release"]
    assert [e["exception_id"] for e in events if e["kind"] == "exception.catch"] == [second, first]

    partial = """int count;
struct A { ~A(){count++;} };
struct B { A a; B(){throw 41;} ~B(){count = -100;} };
int main(){ try{B b;}catch(...){return 41 + count;}return 0; }"""
    result = observed(job(partial, observe=["lifetime"]))
    events = check_events(result["lifetime"])
    assert [e["target_type"] for e in events if e["kind"] == "exception.unwind"] == ["A"]
    assert next(e for e in events if e["kind"] == "exception.catch")["target_type"] == "..."

    # The throwing array element already entered its destructor normally.
    # Only its remaining sibling is destroyed for this exception.
    source = (ROOT / "tests/conformance/cases/language/unwind-arr.cpp").read_text()
    result = observed(job(source, observe=["lifetime"]))
    events = check_events(result["lifetime"])
    assert actions(events) == ["throw", "propagate", "defer", "unwind", "dispatch",
                               "catch", "leave", "release"]
    assert events[3]["target_type"] == "E" and events[3]["offset"] == "0"

    # A normal local in the member destructor is one frame deeper.
    family = """int n;
struct Inner { ~Inner(){ n++; } };
struct Member { ~Member(){ Inner normal; n+=2; } };
struct Box { Member m; ~Box() noexcept(false){throw 39;} };
int main(){try {Box b;} catch(int x){return n+x;}return 1;}"""
    result = observed(job(family, observe=["lifetime"]))
    events = check_events(result["lifetime"])
    assert [e["target_type"] for e in events if e["kind"] == "exception.unwind"] == ["Member"]

    # A failure to initialize a by-value handler never activates it.
    failed_copy = """struct X { X(){} X(const X&){throw 1;} };
int main(){try{throw X{};}catch(X x){return 0;}catch(...){return 1;}}"""
    result = observed(job(failed_copy, observe=["lifetime"]))
    assert result["diagnostics"][0]["code"] == "E.vm.terminate"
    events = check_events(result["lifetime"])
    assert actions(events) == ["throw", "dispatch", "throw", "propagate", "dispatch", "terminate"]
    assert events[-1]["exception_id"] == events[2]["id"]

    second_throw = """struct Inner {~Inner() noexcept(false){throw 2;}};
int main(){try{Inner i;throw 1;}catch(...){return 0;}}"""
    result = observed(job(second_throw, observe=["lifetime"]))
    assert result["diagnostics"][0]["code"] == "E.vm.terminate"
    events = check_events(result["lifetime"])
    assert actions(events) == ["throw", "unwind", "throw", "propagate", "terminate"]
    assert events[-1]["exception_id"] == events[2]["id"]

    payload = """int n;
struct P {
  int i;
  P(int x) : i(x) {}
  P(const P& p) : i(p.i) { n += 1; }
  ~P(){ n+=2; }
};
int main(){int x; try{throw P(37);}catch(P value){x=value.i;}return x+n;}"""
    result = observed(job(payload, observe=["lifetime"]))
    events = check_events(result["lifetime"])
    assert actions(events) == ["throw", "dispatch", "catch", "leave", "release"]
    assert all(e["type"] == "P" for e in events)

    # Hand ownership to another thread through pthread_join. These
    # operations are the same ones used by the exception_ptr header.
    cross = """using Id = unsigned long;
extern "C" int pthread_create(Id*, const void*, void* (*)(void*), void*);
extern "C" int pthread_join(Id, void**);
void *work(void*) {
  try {throw 42;}
  catch (...) {return __builtin_cfcpp_exception(current);}
}
int main(){
  Id id;
  void* p = nullptr;
  pthread_create(&id, nullptr, work, nullptr);
  pthread_join(id, &p);
  try {__builtin_cfcpp_exception(rethrow, p);}
  catch(int n) {__builtin_cfcpp_exception(release, p);return n;}
  return 0;
}"""
    result = observed(job(cross, observe=["lifetime"],
                          analysis={"model": "thread-schedules/1", "mode": "record", "quantum": 4096}))
    events = check_events(result["lifetime"])
    assert {e["exception_id"] for e in events} == {events[0]["id"]}
    assert [e["thread"] for e in events if e["kind"] == "exception.catch"] == [2, 1]
    assert "rethrow-pointer" in actions(events) and actions(events)[-1] == "release"

    failed = observed(job("""void unsafe(){throw 42;}
int main(){unsafe();}""", observe=["lifetime"]))
    assert failed["diagnostics"][0]["code"] == "E.vm.terminate"
    assert actions(check_events(failed["lifetime"])) == ["throw", "propagate", "terminate"]

    # The same operations have an evaluation-local timeline in the
    # constant evaluator. Its call trace and exception trace are bounded
    # independently of the number of frontend semantic events.
    source = """struct Guard {
  int &n;
  constexpr ~Guard(){ ++n; }
};
constexpr int f(){
  int total=0;
  try{ Guard g{total}; throw 41; }
  catch(int x) {return total+x;}
  return 0;
}
constexpr int result=f();
int main(){return result;}"""
    profile = {"edition": "c++26"}
    report = observed(job(source, profile=profile, observe=["semantics", "lifetime"]))
    assert not check_events(report["lifetime"])
    folded = next(e for e in report["semantics"]["events"] if e.get("result_bits") == "42")
    assert actions(check_events(folded["exception_trace"])) == [
        "throw", "unwind", "dispatch", "catch", "leave", "release"]
    rejected = submit(job(source, profile={"edition": "c++23"}, observe=["semantics"]))
    assert rejected["diagnostics"][0]["code"] == "E.constexpr"
    assert any(e.get("outcome") == "failed" and "exception_trace" not in e
               for e in rejected["semantics"]["events"] if e["kind"] == "constant.evaluate")

    repeated = """constexpr int scale(int n){
  int x=0;
  for(int i=0;i<n;++i)
    try{throw i;}catch(int k){++x;}
  return x;
}
constexpr int result=scale(42);
int main(){return result;}"""
    report = observed(job(repeated, profile=profile, observe=["semantics"]))
    folded = next(e for e in report["semantics"]["events"] if e.get("result_bits") == "42")
    trace = folded["exception_trace"]
    assert trace["truncated"] and len(check_events(trace)) == 32
    assert not report["semantics"]["truncated"]
