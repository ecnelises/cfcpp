#!/usr/bin/env python3
"""Exercise the checker, replay counterexamples and validate real optimizer output."""
import argparse
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from cases import functions


HERE = Path(__file__).resolve().parent
TARGETS = ("x86_64-linux", "aarch64-linux", "riscv64-linux",
           "aarch64-darwin", "x86_64-windows-gnu", "x86_64-windows-msvc", "aarch64-windows")


def require(condition, message):
    if not condition:
        raise AssertionError(message)


def module(functions):
    return json.dumps({"format": "cfcpp.ir/1", "target": TARGETS[0],
                       "functions": functions}, sort_keys=True).encode()


def replay(vm, path, rows, side):
    def signed(n):
        return n - (1 << 64) if n >= 1 << 63 else n

    requests = [dict(id=row["name"], entry=row["name"],
                     args=list(map(signed, row["counterexample"]["args"]))) for row in rows]
    data = "".join(json.dumps(request) + "\n" for request in requests)
    p = subprocess.run([vm, "--batch", path], capture_output=True, input=data.encode(),
                       timeout=60, check=True)
    for index, (row, raw) in enumerate(zip(rows, p.stdout.splitlines(), strict=True), 1):
        witness = row["counterexample"]
        outcome = witness[side]
        result = json.loads(raw)
        require(result["format"] == "cfcpp.vm.result/1" and result["line"] == index and
                result["id"] == row["name"], result)
        if result["status"] == "ok":
            observed = {"outcome": "return"}
            if row["return"] != "void":
                x = result["result"]
                observed["value"] = x % (1 << 64) if row["return"] == "u64" else x
        else:
            require(result["status"] == "error", result)
            error = result["error"]
            if error["code"] == "E.vm.trap":
                observed = {"outcome": "trap"}
            else:
                require(error["code"].startswith("E.vm.ub."), error)
                observed = {"outcome": "undefined"}
        require(outcome == observed, (row["name"], side, witness, observed))


class Suite:
    def __init__(self, options, work):
        self.bin = options.bin
        self.output = options.artifacts
        self.work = work
        self.groups = []
        self.replayed = 0
        self.checked = set()

    def artifact(self, key, extension):
        path = self.output / (key + extension)
        if path not in self.checked:
            data = path.read_bytes()
            require(sha256(data).hexdigest() == key, path)
            if extension == ".smt2":
                require(data.startswith(b"(set-logic QF_BV)") and
                        data.count(b"(check-sat)") == 1, path)
            self.checked.add(path)
        return path

    def check(self, group, data, *flags, expected=None):
        cmd = [self.bin / "cfcpp-verify", "-", "--emit", self.output, "--timeout", "20000", *flags]
        p = subprocess.run(cmd, input=data, capture_output=True, timeout=600)
        require(p.returncode in (0, 1), (cmd, p.returncode, p.stderr[:500], p.stdout[:500]))
        report = json.loads(p.stdout)
        require(report["format"] == "cfcpp.refinement/1", report)
        inputs = {key: self.artifact(report[key + "_sha256"], ".cfir")
                  for key in ("source", "target")}
        rows = report["functions"]
        if expected is None:
            expected = {f["name"]: "PROVED" for f in json.loads(data)["functions"]}
        require(rows and len(rows) == len(expected) and
                {r["name"] for r in rows} == expected.keys(), group)
        require(Counter(r["status"] for r in rows) == report["counts"], group)
        require((p.returncode == 0) == (set(expected.values()) == {"PROVED"}), group)
        for row in rows:
            name = row["name"]
            row["expected"] = expected[name]
            require(row["status"] == row["expected"], (group, row))
            if row["status"] == "UNSUPPORTED":
                require(row["reason"] and "domain" not in row, row)
                continue
            for query in ("domain", "violation"):
                self.artifact(row[query + "_sha256"], ".smt2")
            if "lemmas_sha256" in row:
                self.artifact(row["lemmas_sha256"], ".smt2")
                require(row["lemmas"] == "unsat", row)
            answers = {"PROVED": ("sat", "unsat"), "COUNTEREXAMPLE": ("sat", "sat"),
                       "VACUOUS": ("unsat", "unsat")}
            require((row["domain"], row["violation"]) == answers[row["expected"]], row)
        witnesses = [r for r in rows if r["expected"] == "COUNTEREXAMPLE"]
        if witnesses:
            for side, path in inputs.items():
                replay(self.bin / "cfcpp-vm", path, witnesses, side)
            self.replayed += len(witnesses)
        report["id"] = group
        self.groups.append(report)
        print(group, report["counts"], flush=True)
        return {r["name"]: r for r in rows}

    def relations(self):
        expected, original, mutated = zip(*functions())
        controls = self.work / "controls.cfir"
        controls.write_bytes(module(mutated))
        expected = {f["name"]: e for f, e in zip(original, expected)}
        self.check("relations", module(original), "--against", controls, expected=expected)
        cases = [f for f in original if expected[f["name"]] == "PROVED"]
        for opt in ("-O1", "-O2"):
            rows = self.check(f"optimizer.{opt[1:]}", module(cases), opt)
            for row in rows.values():
                family, law, kind = row["name"].split(".")
                if opt == "-O2":
                    if family in ("identity", "commuted", "roundtrip", "inverse", "representation"):
                        require(row["target_ops"] == {"arg": 1, "ret": 1}, row)
                    if family in ("absorbing", "self", "partial", "reuse"):
                        result = "arg" if family == "self" and law in ("and", "or") else "const"
                        require(row["target_ops"] == {result: 1, "ret": 1}, row)
                    if family == "power":
                        op = "and" if law.startswith("mod") else "shr" if law.startswith("div") else "shl"
                        require(row["target_ops"] == {"arg": 1, "const": 1, op: 1, "ret": 1}, row)
                if row["name"].startswith("bits.") and "complement" not in row["name"]:
                    require(row["target_ops"] == {"const": 1, "ret": 1}, row)

    def byte_states(self, target, year):
        # The oracle replaces only the public predicates, leaving the
        # signatures and compiled helper definitions identical. A defined,
        # true result must be refined by each implementation for every input.
        laws = ("deposit", "update", "disjoint", "compression", "recover",
                "observe", "merge", "read_after_write", "neighbors",
                "last_write", "commute")
        mutants = ("overwrite", "omit_indeterminate", "whole_byte", "first_error")
        expected = {"byte_" + name: "PROVED" for name in laws}
        expected.update({"mutant_" + name: "COUNTEREXAMPLE" for name in mutants})
        flags = [arg for name in expected for arg in ("--function", name)]
        cmd = [self.bin / "cfcpp-fe", "--target=" + target, f"-std=c++{year}",
               HERE / "byte_laws.cpp"]
        original = subprocess.run(cmd, capture_output=True, check=True, timeout=30).stdout
        oracle = json.loads(original)
        public = {f["name"] for f in oracle["functions"] if not f.get("local")}
        require(public == expected.keys(), public)
        for function in oracle["functions"]:
            if function["name"] in public:
                require(function["return"] == "bool", function["name"])
                function["code"] = [dict(op="const", type="bool", id=1, imm=1),
                                    dict(op="ret", args=[1])]
        data = json.dumps(oracle, sort_keys=True).encode()
        candidate = self.work / "bytes.cfir"
        for level in ("-O0", "-O2"):
            optimized = subprocess.run([self.bin / "cfcpp-opt", level, "-"], input=original,
                                       capture_output=True, check=True, timeout=30).stdout
            candidate.write_bytes(optimized)
            group = f"storage.c++{year}.{target}.{level[1:]}"
            self.check(group, data, "--against", candidate, *flags, expected=expected)

    def source(self, target, year):
        path = HERE / "scalars.cpp"
        cmd = [self.bin / "cfcpp-fe", "--target=" + target, f"-std=c++{year}", path]
        module = subprocess.run(cmd, capture_output=True, check=True, timeout=30).stdout
        for opt in ("-O1", "-O2"):
            group = f"frontend.c++{year}.{target}.{opt[1:]}"
            rows = self.check(group, module, opt)
            require(len(rows) == 15, group)
            require(rows["top"]["params"] == ["i32" if "windows" in target else "i64"], group)
            require("store" not in rows["replaced"]["target_ops"], group)
            require(rows["twice"]["source_ops"]["trap"] == 3, group)
            require(rows["folded"]["target_ops"] == {"const": 1, "ret": 1}, group)

    def limits(self):
        loop = (HERE.parent / "ir" / "loop.json").read_bytes()
        self.check("unsupported.cycle", loop, expected={"sum": "UNSUPPORTED", "main": "UNSUPPORTED"})
        source = b"""
        extern "C" {
          int by_address(int *x) { return *x; }
          double product(double x) { return x*x; }
          unsigned outside(unsigned);
          unsigned external(unsigned n) { return outside(n); }
          int loads(int n) { volatile int x=n; return x; }
          int recursive(int n) { return n>0 ? recursive(n-1) : 0; }
          int global;
          int statics() { return global; }
        }"""
        cmd = [self.bin / "cfcpp-fe", "--target=" + TARGETS[0], "-"]
        data = subprocess.run(cmd, input=source, capture_output=True, check=True, timeout=30).stdout
        self.check("unsupported.effects", data,
                   expected={name: "UNSUPPORTED" for name in
                             ("by_address", "product", "external", "loads", "recursive", "statics")})

    def result(self):
        summary = Counter()
        for group in self.groups:
            summary.update(group["counts"])
        return {"format": "cfcpp.verification/1", "groups": self.groups,
                "counts": dict(summary), "counterexamples_replayed": self.replayed,
                "artifacts": len(self.checked)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=Path("build/bin"))
    parser.add_argument("--json", type=Path, default=Path("build/verification.json"))
    parser.add_argument("--artifacts", type=Path, default=Path("build/obligations"))
    parser.add_argument("--target", choices=TARGETS, action="append")
    parser.add_argument("--year", type=int, choices=(20, 23, 26), action="append")
    args = parser.parse_args()
    with TemporaryDirectory() as temp:
        suite = Suite(args, Path(temp))
        suite.relations()
        suite.limits()
        for year in args.year or (20, 23, 26):
            for target in args.target or TARGETS:
                suite.source(target, year)
                suite.byte_states(target, year)
        result = suite.result()
    args.json.parent.mkdir(parents=True, exist_ok=True)
    args.json.write_text(json.dumps(result, sort_keys=True, indent=2) + "\n")
    print(result["counts"], "replayed", result["counterexamples_replayed"])


if __name__ == "__main__":
    main()
