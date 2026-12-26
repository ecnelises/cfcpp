#!/usr/bin/env python3
"""Check integer CFIR refinements and emit replayable SMT-LIB obligations."""
import argparse
from collections import Counter, defaultdict, deque
from contextlib import contextmanager
import ctypes
import ctypes.util
from dataclasses import dataclass, field
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys


FORMAT = "cfcpp.refinement/1"
MODEL = "cfcpp.integer/1"
WIDTH = {f"{k}{w}": w for k in "iu" for w in (8, 16, 32, 64)}
WIDTH["bool"] = 8
BINARY = {"add": "bvadd", "sub": "bvsub", "mul": "bvmul",
          "and": "bvand", "or": "bvor", "xor": "bvxor", "shl": "bvshl"}
PREDICATE = {"eq": "=", "ne": "distinct"}
TERMINALS = {"branch", "jump", "ret", "trap"}


class Unsupported(Exception):
    """The model cannot cover an operation in this function."""


def width(kind):
    if kind not in WIDTH:
        raise Unsupported(f"unmodeled type {kind}")
    return WIDTH[kind]


def sort(kind):
    return "Bool" if kind == "predicate" else f"(_ BitVec {width(kind)})"


def literal(n, kind):
    w = width(kind)
    if kind == "bool":
        n = int(n != 0)
    return f"(_ bv{n % (1 << w)} {w})"


def truth(value, kind):
    return f"(distinct {value} {literal(0, kind)})"


def boolean(test):
    return f"(ite {test} #x01 #x00)"


def resize(value, src, dst):
    if dst == "bool":
        return boolean(truth(value, src))
    old, new = width(src), width(dst)
    if old == new:
        return value
    if old > new:
        return f"((_ extract {new - 1} 0) {value})"
    extend = "sign_extend" if src.startswith("i") else "zero_extend"
    return f"((_ {extend} {new - old}) {value})"


def either(predicates):
    if not predicates:
        return "false"
    if len(predicates) == 1:
        return predicates[0]
    return "(or " + " ".join(predicates) + ")"


def bit_count(op, value, kind, formula):
    # Each bit is selected explicitly, independently of the target algorithm.
    n = width(kind)
    result = literal(0 if op == "popcount" else n, kind)
    for i in range(n):
        k = n - 1 - i if op == "ctz" else i
        bit = f"((_ extract {k} {k}) {value})"
        if op == "popcount":
            term = f"((_ zero_extend {n - 1}) {bit})"
            if value in formula.inverse:
                # Keep the sum linear in individual bits. Each replacement
                # is checked separately, without a source-domain assumption.
                original = formula.inverse[value]
                part = f"((_ extract {k} {k}) {original})"
                extended = f"((_ zero_extend {n - 1}) {part})"
                linear = f"(bvsub {literal(1, kind)} {extended})"
                formula.lemmas.append(f"(distinct {term} {linear})")
                term = linear
            result = f"(bvadd {result} {term})"
        else:
            count = literal(n - 1 - i, kind)
            result = f"(ite (= {bit} #b1) {count} {result})"
    return result


def arithmetic(op, src, dst, a, b, formula):
    """Return a bit-vector and the condition under which it is defined."""
    bits = width(src)
    signed = src.startswith("i")
    mode = "s" if signed else "u"
    valid = "true"
    if op in ("cast", "bitcast"):
        if op == "bitcast" and dst == "bool":
            valid = f"(bvule {a} #x01)"
        return resize(a, src, dst), valid
    if op in ("clz", "ctz", "popcount"):
        return bit_count(op, a, src, formula), valid
    if op in ("neg", "not"):
        # Bool has 0 and 1 as its canonical byte representations.
        value = f"(bv{op} {a})"
    elif op in PREDICATE:
        return boolean(f"({PREDICATE[op]} {a} {b})"), valid
    elif op in ("le", "lt", "ge", "gt"):
        return boolean(f"(bv{mode}{op} {a} {b})"), valid
    else:
        if op in ("div", "mod"):
            valid = truth(b, src)
            if signed:
                minimum = literal(1 << (bits - 1), src)
                overflow = f"(and (= {a} {minimum}) (= {b} {literal(-1, src)}))"
                valid = f"(and {valid} (not {overflow}))"
            name = "bv" + mode + ("div" if op == "div" else "rem")
        elif op == "shr":
            name = "bvashr" if signed else "bvlshr"
        elif op in BINARY:
            name = BINARY[op]
        else:
            raise Unsupported(f"unmodeled operation {op}")
        if op in ("shl", "shr"):
            valid = f"(bvult {b} (_ bv{bits} {bits}))"
        value = f"({name} {a} {b})"
    return resize(value, dst, dst), valid


def ordered(code):
    """Visit every reachable instruction after all its predecessors."""
    labels = {x["imm"]: i for i, x in enumerate(code) if x["op"] == "label"}
    edges = {}
    incoming = Counter()
    stack = [0]
    while stack:
        i = stack.pop()
        if i in edges:
            continue
        inst = code[i]
        op = inst["op"]
        if op == "branch":
            edges[i] = [labels[inst[key]] for key in ("imm", "extra")]
        elif op == "jump":
            edges[i] = [labels[inst["imm"]]]
        elif op in TERMINALS:
            edges[i] = []
        else:
            edges[i] = [i + 1]
        incoming.update(edges[i])
        stack.extend(edges[i])
    queue = deque([0] if not incoming[0] else [])
    order = []
    while queue:
        i = queue.popleft()
        order.append((i, edges[i]))
        for j in edges[i]:
            incoming[j] -= 1
            if not incoming[j]:
                queue.append(j)
    if len(order) != len(edges):
        raise Unsupported("reachable cycle in control flow")
    return order


@dataclass
class Slot:
    size: int
    kind: str = ""
    written: str = "false"
    value: str = ""
    points_to: set = field(default_factory=set)

    def access(self, kind):
        storage = "u64" if kind == "ptr" else kind
        if width(storage) != 8 * self.size or self.kind and kind != self.kind:
            raise Unsupported("partial or mixed-type stack access")
        if not self.kind:
            self.kind = kind
            self.value = literal(0, storage)


@dataclass
class Outcome:
    returned: str
    trapped: str
    value: str


class Formula:
    def __init__(self):
        self.lines = ["(set-logic QF_BV)", "(set-option :produce-models true)"]
        self.inputs = []
        self.outputs = []
        self.steps = 0
        self.terms = {}
        self.inverse = {}
        self.lemmas = []

    def declare(self, name, kind):
        self.lines.append(f"(declare-fun {name} () {sort(kind)})")
        return name

    def bind(self, kind, value, name=None):
        # Keep the file linear in the size of the data-flow graph. Sharing
        # large terms via nested macro definitions can expand exponentially.
        if name is None:
            key = kind, value
            if key in self.terms:
                return self.terms[key]
            name = self.terms[key] = f"v{len(self.lines)}"
        self.declare(name, kind)
        self.lines.append(f"(assert (= {name} {value}))")
        return name

    def argument(self, kind):
        name = self.declare(f"arg{len(self.inputs)}", kind)
        self.inputs.append(name)
        if kind == "bool":
            self.lines.append(f"(assert (bvule {name} #x01))")
        return name

    def guard(self, current, predicate):
        if predicate == "true" or current == predicate:
            return current
        if current == "true":
            return predicate
        return self.bind("predicate", f"(and {current} {predicate})")

    def join(self, predicates):
        if "true" in predicates:
            return "true"
        predicates = list(dict.fromkeys(p for p in predicates if p != "false"))
        return (self.bind("predicate", either(predicates))
                if len(predicates) > 1 else either(predicates))

    def select(self, kind, condition, yes, no):
        if condition == "true" or yes == no:
            return yes
        if condition == "false":
            return no
        storage = "u64" if kind == "ptr" else kind
        return self.bind(storage, f"(ite {condition} {yes} {no})")

    def outcome(self, prefix, kind, result):
        fields = {"defined": ("predicate", either([result.returned, result.trapped])),
                  "trapped": ("predicate", result.trapped)}
        if kind != "void":
            fields["value"] = kind, result.value
        for key, (ty, value) in fields.items():
            self.outputs.append(self.bind(ty, value, prefix + "_" + key))
        if prefix == "source":
            self.domain = self.lines.copy()

    def query(self, kind):
        different = "(distinct source_trapped target_trapped)"
        if kind != "void":
            different = (f"(or {different} (and (not source_trapped) "
                         "(distinct source_value target_value)))")
        # Check the premise in isolation. No target equation can exclude
        # a source input from the domain check.
        domain = self.domain + ["(assert source_defined)", "(check-sat)"]
        violation = self.lines + ["(assert source_defined)",
                                  f"(assert (or (not target_defined) {different}))",
                                  "(check-sat)"]
        queries = {"domain": domain, "violation": violation}
        if self.lemmas:
            queries["lemmas"] = self.lines + [f"(assert {either(self.lemmas)})", "(check-sat)"]
        return {k: "\n".join(v) + "\n" for k, v in queries.items()}


class Stack:
    """Addresses are opaque identities for local full-slot accesses."""

    def __init__(self, formula):
        self.formula = formula
        self.slots = {}
        self.points_to = {}

    def allocate(self, inst):
        i = inst["id"]
        self.slots[i] = Slot(inst["imm"])
        self.points_to[i] = {i}
        return "ptr", literal(i, "u64")

    def candidates(self, address, value):
        targets = self.points_to[address]
        self.formula.steps += len(targets)
        if self.formula.steps > 100000:
            raise Unsupported("too many possible stack accesses")
        for i in sorted(targets):
            active = "true" if len(targets) == 1 else f"(= {value} {literal(i, 'u64')})"
            yield self.slots[i], active

    def store(self, pc, args, registers):
        f = self.formula
        address, source = args
        kind, operand = registers[source]
        for slot, hit in self.candidates(address, registers[address][1]):
            slot.access(kind)
            active = f.guard(pc, hit)
            # Topological order permits a single state per slot. A store
            # on another branch leaves the current path's value intact.
            slot.value = f.select(kind, active, operand, slot.value)
            slot.written = f.join([active, slot.written])
            if kind == "ptr":
                slot.points_to.update(self.points_to[source])

    def load(self, pc, inst, registers):
        f = self.formula
        address = inst["args"][0]
        kind, dst = inst["type"], inst["id"]
        value = literal(0, "u64" if kind == "ptr" else kind)
        valid = []
        if kind == "ptr":
            self.points_to[dst] = set()
        for slot, hit in self.candidates(address, registers[address][1]):
            slot.access(kind)
            valid.append(f.guard(hit, slot.written))
            value = f.select(kind, hit, slot.value, value)
            if kind == "ptr":
                self.points_to[dst].update(slot.points_to)
        registers[dst] = (kind, value)
        return f.guard(pc, f.join(valid))


class Encoder:
    """Execute an acyclic function over guarded scalar state."""

    def __init__(self, module, formula):
        self.functions = {f["name"]: f for f in module["functions"]}
        self.formula = formula
        self.operations = Counter()

    def run(self, name, arguments, callers=()):
        if name not in self.functions:
            raise Unsupported(f"unresolved call to {name}")
        if name in callers or len(callers) >= 64:
            raise Unsupported(f"recursive or deep call to {name}")
        function = self.functions[name]
        if function.get("variadic") or callers and function.get("weak"):
            raise Unsupported(f"variadic or replaceable callee {name}")
        result = function["return"]
        value = "" if result == "void" else literal(0, result)
        code = function["code"]
        if len(code) > 100000:
            raise Unsupported("function exceeds the instruction limit")
        f = self.formula
        order = ordered(code)
        f.steps += len(order)
        if f.steps > 100000:
            raise Unsupported("expanded function exceeds the instruction limit")

        paths = defaultdict(list)
        paths[0].append("true")
        registers = {}
        stack = Stack(f)
        returns = []
        traps = []
        for i, successors in order:
            x = code[i]
            op, args = x["op"], x.get("args", [])
            dst = x.get("type", "void")
            self.operations[op] += 1
            pc = f.join(paths.pop(i))
            if x.get("volatile"):
                raise Unsupported(f"volatile {op} in {name} at {i}")
            if dst != "void" and (dst != "ptr" or op not in ("alloc", "load")):
                width(dst)
            if op not in ("load", "store") and any(registers[a][0] == "ptr" for a in args):
                raise Unsupported(f"escaping stack address in {name} at {i}")

            if op == "alloc":
                registers[x["id"]] = stack.allocate(x)
            elif op == "arg":
                registers[x["id"]] = (dst, arguments[x["imm"]])
            elif op == "const":
                registers[x["id"]] = (dst, literal(x["imm"], dst))
            elif op == "load":
                pc = stack.load(pc, x, registers)
            elif op == "store":
                stack.store(pc, args, registers)
            elif op == "branch":
                kind, operand = registers[args[0]]
                taken = truth(operand, kind)
                paths[successors[0]].append(f.guard(pc, taken))
                paths[successors[1]].append(f.guard(pc, f"(not {taken})"))
                continue
            elif op == "ret":
                returns.append(pc)
                if args:
                    current = registers[args[0]][1]
                    value = f.select(result, pc, current, value)
            elif op == "trap":
                traps.append(pc)
            elif op == "call":
                actual = [registers[a][1] for a in args]
                # Callees have private storage. Only their return and trap
                # guards become observable on paths reaching this call.
                child = self.run(x["symbol"], actual, callers + (name,))
                traps.append(f.guard(pc, child.trapped))
                pc = f.guard(pc, child.returned)
                if dst != "void":
                    registers[x["id"]] = (dst, child.value)
            elif op not in ("nop", "label", "jump"):
                if not args or dst == "void":
                    raise Unsupported(f"unmodeled operation {op} in {name} at {i}")
                src, a = registers[args[0]]
                b = registers[args[1]][1] if len(args) > 1 else None
                expr, valid = arithmetic(op, src, dst, a, b, f)
                pc = f.guard(pc, valid)
                term = f.bind(dst, expr)
                if op == "not" and dst != "bool":
                    f.inverse[term] = a
                registers[x["id"]] = (dst, term)

            for j in successors:
                paths[j].append(pc)

        return Outcome(f.join(returns), f.join(traps), value)


class Solver:
    """Use the Z3 shared library only to run generated SMT-LIB commands."""

    def __init__(self, timeout):
        self.timeout = timeout
        path = ctypes.util.find_library("z3")
        if not path:
            raise OSError("libz3 was not found. Install it or use --emit-only")
        self.library = ctypes.CDLL(path)
        ptr, string = ctypes.c_void_p, ctypes.c_char_p

        def bind(name, result, *args):
            fn = getattr(self.library, "Z3_" + name)
            fn.argtypes = args
            fn.restype = result
            return fn

        self.version = bind("get_full_version", string)().decode()
        self.new_config = bind("mk_config", ptr)
        self.delete_config = bind("del_config", None, ptr)
        self.new_context = bind("mk_context", ptr, ptr)
        self.delete_context = bind("del_context", None, ptr)
        self.handler = bind("set_error_handler", None, ptr, ptr)
        self.execute = bind("eval_smtlib2_string", string, ptr, string)
        self.error = bind("get_error_code", ctypes.c_int, ptr)

    @contextmanager
    def context(self):
        config = self.new_config()
        try:
            ctx = self.new_context(config)
        finally:
            self.delete_config(config)

        def run(command):
            response = self.execute(ctx, command.encode("ascii"))
            answer = (response or b"").decode().strip()
            if self.error(ctx) or "(error " in answer:
                raise ValueError(f"solver rejected obligation {answer[:512]}")
            return answer

        try:
            self.handler(ctx, None)
            yield run
        finally:
            self.delete_context(ctx)

    def check(self, queries, formula, row):
        option = f"(set-option :timeout {self.timeout})\n"
        if "lemmas" in queries:
            with self.context() as run:
                row["lemmas"] = run(option + queries["lemmas"])
            if row["lemmas"] == "unknown":
                return "UNKNOWN"
            if row["lemmas"] != "unsat":
                raise ValueError("invalid bit-vector encoding lemma")
        with self.context() as run:
            row["domain"] = run(option + queries["domain"])
        with self.context() as run:
            row["violation"] = run(option + queries["violation"])
            answers = row["domain"], row["violation"]
            if set(answers) - {"sat", "unsat", "unknown"}:
                raise ValueError(f"unexpected solver answer {answers}")
            if answers[0] == "unsat":
                return "VACUOUS"
            if "unknown" in answers:
                return "UNKNOWN"
            if answers[1] == "unsat":
                return "PROVED"
            names = formula.inputs + formula.outputs
            model = run("(get-value (" + " ".join(names) + "))")
            row["counterexample"] = witness(model, names, row)
            return "COUNTEREXAMPLE"


def witness(model, names, row):
    values = {}
    for name, raw in re.findall(
            r"\((\w+)\s+(true|false|#x[0-9a-fA-F]+|#b[01]+|\(_ bv\d+ \d+\))\)", model):
        if raw.startswith("#"):
            values[name] = int("0" + raw[1:], 0)
        elif raw.startswith("(_"):
            values[name] = int(raw.split()[1][2:])
        else:
            values[name] = raw == "true"
    if set(values) != set(names):
        raise ValueError(f"unexpected model {model[:512]}")

    def number(name, kind):
        value = values[name]
        if kind.startswith("i") and value >= 1 << (width(kind) - 1):
            value -= 1 << width(kind)
        return value

    def outcome(prefix):
        if not values[prefix + "_defined"]:
            return {"outcome": "undefined"}
        if values[prefix + "_trapped"]:
            return {"outcome": "trap"}
        item = {"outcome": "return"}
        if row["return"] != "void":
            item["value"] = number(prefix + "_value", row["return"])
        return item

    return {"args": [number(f"arg{i}", k) for i, k in enumerate(row["params"])],
            "source": outcome("source"), "target": outcome("target")}


def digest(data):
    return hashlib.sha256(data).hexdigest()


def save(directory, data, extension):
    key = digest(data)
    if directory is not None:
        (directory / (key + extension)).write_bytes(data)
    return key


def obligation(options, source, target, function, solver):
    name, kind = function["name"], function["return"]
    row = {"name": name, "params": function["params"], "return": kind}
    formula = Formula()
    try:
        arguments = [formula.argument(k) for k in row["params"]]
        for prefix, module in (("source", source), ("target", target)):
            encoder = Encoder(module, formula)
            result = encoder.run(name, arguments)
            formula.outcome(prefix, kind, result)
            row[prefix + "_ops"] = dict(encoder.operations)
        queries = formula.query(kind)
        for key, text in queries.items():
            row[key + "_sha256"] = save(options.emit, text.encode("ascii"), ".smt2")
        row["status"] = solver.check(queries, formula, row) if solver else "EMITTED"
    except Unsupported as error:
        row.update(status="UNSUPPORTED", reason=str(error))
    return row


def translate(opt, data, level):
    proc = subprocess.run([opt, level, "-"], input=data, capture_output=True)
    if proc.returncode:
        message = proc.stderr.decode(errors="replace").strip()
        raise ValueError(f"cfcpp-opt {level} failed ({proc.returncode}) {message[:1000]}")
    return proc.stdout


def interface(module):
    # A changed signature, linkage, global or dialect invalidates the
    # comparison before any function-level proof can be accepted.
    functions = {f["name"]: {k: v for k, v in f.items() if k != "code"}
                 for f in module["functions"]}
    return {**module, "functions": functions}


def verify(options):
    data = sys.stdin.buffer.read() if options.source == "-" else Path(options.source).read_bytes()
    original = translate(options.opt, data, "-O0")
    if options.against:
        candidate = translate(options.opt, options.against.read_bytes(), "-O0")
    else:
        candidate = translate(options.opt, original, options.level)
    source, target = json.loads(original), json.loads(candidate)
    if interface(source) != interface(target):
        raise ValueError("module interfaces, targets or global data differ")
    if source["target"] == "vm":
        raise ValueError("the integer model requires native CFIR")
    selected = set(options.function)
    missing = selected.difference(f["name"] for f in source["functions"])
    if missing:
        raise ValueError("unknown function " + ", ".join(sorted(missing)))
    if not source["functions"]:
        raise ValueError("no functions to compare")

    solver = None if options.emit_only else Solver(options.timeout)
    if options.emit:
        options.emit.mkdir(parents=True, exist_ok=True)
    report = {"format": FORMAT, "model": MODEL, "target": source["target"],
              "standard": source["standard"], "scope": "selected" if selected else "all",
              "comparison": "explicit" if options.against else options.level,
              "source_sha256": save(options.emit, original, ".cfir"),
              "target_sha256": save(options.emit, candidate, ".cfir"),
              "encoder_sha256": digest(Path(__file__).read_bytes()),
              "optimizer_sha256": digest(options.opt.read_bytes())}
    if solver:
        report["solver"] = {"name": "Z3", "version": solver.version, "timeout_ms": options.timeout}
    rows = [obligation(options, source, target, f, solver) for f in source["functions"]
            if not selected or f["name"] in selected]
    report["functions"] = rows
    counts = Counter(row["status"] for row in rows)
    report["counts"] = dict(counts)
    expected = "PROVED" if solver else "EMITTED"
    report["status"] = (expected if counts[expected] == len(rows)
                        else "COUNTEREXAMPLE" if counts["COUNTEREXAMPLE"] else "INCOMPLETE")
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", help="CFIR path, or - for standard input")
    optimizer = "cfcpp-opt.exe" if sys.platform == "win32" else "cfcpp-opt"
    parser.add_argument("--opt", type=Path, default=Path(__file__).resolve().with_name(optimizer),
                        help="path to cfcpp-opt")
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--against", type=Path, help="compare with another CFIR file")
    for level in ("-O0", "-O1", "-O2"):
        group.add_argument(level, dest="level", action="store_const", const=level)
    parser.set_defaults(level="-O2")
    parser.add_argument("--function", action="append", default=[], help="check only this symbol (repeatable)")
    parser.add_argument("--emit", type=Path, help="directory for normalized CFIR and SMT-LIB inputs")
    parser.add_argument("--emit-only", action="store_true", help="export obligations without loading Z3")
    parser.add_argument("--timeout", type=int, default=5000, help="solver milliseconds per query")
    options = parser.parse_args()
    if options.emit_only and not options.emit:
        parser.error("--emit-only requires --emit DIR")
    if not 1 <= options.timeout <= 2147483647:
        parser.error("--timeout must be between 1 and 2147483647")
    try:
        # The optimizer selects its mode from argv[0]. Keep the symlink name.
        options.opt = options.opt.absolute()
        report = verify(options)
    except (AttributeError, KeyError, OSError, ValueError, subprocess.SubprocessError) as error:
        report = {"format": FORMAT, "status": "ERROR", "reason": str(error)}
    print(json.dumps(report, sort_keys=True, separators=(",", ":")))
    if report["status"] == "ERROR":
        return 2
    return int(report["status"] not in ("PROVED", "EMITTED"))


if __name__ == "__main__":
    sys.exit(main())
