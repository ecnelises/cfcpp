"""Declarative relations for independent and end-to-end CFIR checks."""
from dataclasses import dataclass


INTEGERS = [f"{s}{n}" for s in "iu" for n in (8, 16, 32, 64)]
PREDICATES = {"eq", "ne", "lt", "le", "gt", "ge"}


@dataclass
class Case:
    family: str
    name: str
    kind: str
    source: object
    target: object
    expected: str = "PROVED"

    @property
    def key(self):
        return ".".join((self.family, self.name, self.kind))


def expression(case, expr):
    """Build a CFIR function from a typed expression, reusing only arguments."""
    code, arguments = [], {}

    def emit(op, kind, args=(), **fields):
        i = len(code) + 1
        code.append(dict(op=op, type=kind, args=list(args), id=i, **fields))
        return i

    def build(tree):
        kind = case.kind
        if isinstance(tree, str):
            if tree not in arguments:
                arguments[tree] = emit("arg", kind, imm="xy".index(tree))
            return arguments[tree]
        if isinstance(tree, bool):
            return emit("const", "bool", imm=int(tree))
        if isinstance(tree, int):
            return emit("const", kind, imm=tree)
        op, *parts = tree
        if op in ("cast", "bitcast"):
            return emit(op, parts[0], [build(parts[1])])
        return emit(op, "bool" if op in PREDICATES else kind, [build(e) for e in parts])

    result = build(expr)
    ty = code[result - 1]["type"]
    code.append(dict(op="ret", args=[result]))
    return {"name": case.key, "return": ty, "params": [case.kind] * 2, "code": code}


def laws():
    for kind in INTEGERS:
        bits = int(kind[1:])
        for op, n in (("add", 0), ("sub", 0), ("mul", 1), ("div", 1), ("or", 0),
                      ("xor", 0), ("and", -1), ("shl", 0), ("shr", 0)):
            yield Case("identity", op, kind, (op, "x", n), "x")
            if op in ("add", "mul", "and", "or", "xor"):
                yield Case("commuted", op, kind, (op, n, "x"), "x")
        for op, n in (("mul", 0), ("mod", 1), ("and", 0), ("or", -1)):
            yield Case("absorbing", op, kind, (op, "x", n), 0 if op == "mod" else n)
        for op, result in (("sub", 0), ("and", "x"), ("or", "x"), ("xor", 0),
                           ("eq", True), ("ne", False), ("lt", False), ("le", True),
                           ("gt", False), ("ge", True)):
            yield Case("self", op, kind, (op, "x", "x"), result)
        yield Case("inverse", "swapped_sub", kind, ("sub", ("add", "y", "x"), "y"), "x")
        yield Case("inverse", "add", kind, ("add", ("sub", "x", "y"), "y"), "x")
        yield Case("inverse", "swapped_add", kind, ("add", "y", ("sub", "x", "y")), "x")
        for i, expr in enumerate((("x", "y"), ("y", "x"))):
            yield Case("inverse", f"xor{i}", kind, ("xor", ("xor", *expr), "y"), "x")
            yield Case("inverse", f"swap_xor{i}", kind, ("xor", "y", ("xor", *expr)), "x")
        yield Case("inverse", "neg", kind, ("neg", ("neg", "x")), "x")
        yield Case("inverse", "not", kind, ("not", ("not", "x")), "x")
        yield Case("inverse", "sub", kind, ("sub", ("add", "x", "y"), "y"), "x")
        yield Case("reuse", "sum", kind, ("xor", ("add", "x", "y"), ("add", "x", "y")), 0)
        yield Case("partial", "div", kind, ("div", "x", "x"), 1)
        yield Case("partial", "mod", kind, ("mod", "x", "x"), 0)
        yield Case("partial", "dead_div", kind, ("mul", 0, ("div", "x", "y")), 0)
        yield Case("partial", "dead_shl", kind, ("and", ("shl", "x", "y"), 0), 0)
        yield Case("partial", "dead_shr", kind, ("sub", ("shr", "x", "y"), ("shr", "x", "y")), 0)
        for k in (1, 3, bits - 1):
            scale = 1 << k
            if k == 63:
                scale = -scale
            yield Case("power", f"mul{k}", kind, ("mul", "x", scale), ("shl", "x", k))
            yield Case("power", f"scale{k}", kind, ("mul", scale, "x"), ("shl", "x", k))
            if kind.startswith("u"):
                yield Case("power", f"div{k}", kind, ("div", "x", scale), ("shr", "x", k))
                yield Case("power", f"mod{k}", kind, ("mod", "x", scale), ("and", "x", (1 << k) - 1))
        for wide in INTEGERS:
            if int(wide[1:]) >= bits:
                yield Case("roundtrip", wide, kind, ("cast", kind, ("cast", wide, "x")), "x")
        other = ("i" if kind.startswith("u") else "u") + kind[1:]
        yield Case("representation", "signedness", kind,
                   ("bitcast", kind, ("bitcast", other, "x")), "x")
        if kind.startswith("u"):
            for op in ("clz", "ctz", "popcount"):
                for slot, n in enumerate((0, 1, 11, 127, -128, -1)):
                    x = n % (1 << bits)
                    expected = {"clz": bits - x.bit_length(), "popcount": x.bit_count(),
                                "ctz": bits if not x else (x & -x).bit_length() - 1}[op]
                    yield Case("bits", f"{op}{slot}", kind, (op, n), expected)
            yield Case("bits", "complement", kind,
                       ("add", ("popcount", "x"), ("popcount", ("not", "x"))), bits)


def controls():
    for kind in INTEGERS:
        bits = int(kind[1:])
        cases = [
            ("unit_mod", ("mod", "x", 1), 1),
            ("missing_add", ("add", "x", 1), "x"),
            ("bad_and", ("and", "x", 1), "x"),
            ("flipped", ("lt", "x", "y"), ("gt", "x", "y")),
            ("introduce_div", 1, ("div", "x", "x")),
            ("introduce_shift", "x", ("shr", "x", "y")),
            ("narrow_bool", "x", ("cast", kind, ("cast", "bool", "x"))),
            ("invalid_count", 0, ("shl", 0, bits)),
            ("wrong_shift", ("shl", "x", 2), ("shr", "x", 2)),
            ("truncate", "x", ("and", "x", 127)),
        ]
        minimum = -(1 << (bits - 1))
        if kind.startswith("i"):
            cases.extend([("overflow", ("neg", "x"), ("div", "x", -1)),
                          ("mod_sign", ("mod", "x", 2), ("and", "x", 1)),
                          ("div_sign", ("div", "x", 2), ("shr", "x", 1)),
                          ("signed_bound", ("lt", "x", 0), False)])
            yield Case("empty", "min_div", kind, ("div", minimum, -1), 0, "VACUOUS")
            yield Case("empty", "min_mod", kind, ("mod", minimum, -1), 0, "VACUOUS")
        else:
            cases.extend((op, (op, "x"), 0) for op in ("clz", "ctz", "popcount"))
        for name, source, target in cases:
            yield Case("mutation", name, kind, source, target, "COUNTEREXAMPLE")
        yield Case("empty", "division", kind, ("div", "x", 0), 0, "VACUOUS")
        yield Case("empty", "shift", kind, ("shr", "x", bits), 0, "VACUOUS")


def functions():
    relations = list(laws())
    simple = ("identity", "commuted", "absorbing", "self")
    booleans = [Case(c.family, c.name, "bool", c.source, c.target)
                for c in relations if c.kind == "u8" and c.family in simple]
    for case in [*relations, *booleans, *controls()]:
        yield case.expected, expression(case, case.source), expression(case, case.target)
    yield from control_flow()


def control_flow():
    # An unconditional branch to the same block must not duplicate a store.
    # The second store and the last access can also name different locations.
    for same in (False, True):
        for edit in ("preserve", "wrong_arm", "unwritten", "wrong_destination"):
            name = f"storage.{edit}.{'same' if same else 'split'}"

            def function(change):
                code = [
                    dict(op="arg", type="bool", id=1, imm=0),
                    dict(op="alloc", type="ptr", id=2, imm=4, extra=4),
                    dict(op="alloc", type="ptr", id=3, imm=4, extra=4),
                    dict(op="alloc", type="ptr", id=4, imm=8, extra=8),
                    dict(op="const", type="i32", id=5, imm=12),
                    dict(op="const", type="i32", id=6, imm=42),
                    dict(op="store", args=[2, 5]),
                    dict(op="store", args=[3, 6]),
                    dict(op="branch", args=[1], imm=1, extra=1 if same else 2),
                    dict(op="label", imm=1),
                    dict(op="store", args=[4, 3 if change == "wrong_arm" else 2]),
                    dict(op="jump", imm=3),
                    dict(op="label", imm=2),
                    dict(op="store", args=[4, 3]),
                    dict(op="jump", imm=3),
                    dict(op="label", imm=3),
                    dict(op="load", type="ptr", id=7, args=[4]),
                    dict(op="store", args=[3 if change == "wrong_destination" else 7, 6]),
                    dict(op="load", type="i32", id=8, args=[2]),
                    dict(op="ret", args=[8]),
                ]
                if change == "unwritten":
                    del code[10]
                return {"name": name, "return": "i32", "params": ["bool"], "code": code}

            status = "PROVED" if edit == "preserve" else "COUNTEREXAMPLE"
            yield status, function(None), function(edit)

    def trap(name, yes, no):
        return {"name": name, "return": "void", "params": ["bool"], "code": [
            dict(op="arg", type="bool", id=1, imm=0),
            dict(op="branch", args=[1], imm=1, extra=2),
            dict(op="label", imm=1), dict(op=yes),
            dict(op="label", imm=2), dict(op=no)]}

    for edit, yes, no in (("added", "trap", "trap"), ("dropped", "ret", "ret"),
                          ("inverted", "trap", "ret"), ("same", "ret", "trap")):
        name = f"control.trap.{edit}"
        status = "PROVED" if edit == "same" else "COUNTEREXAMPLE"
        yield status, trap(name, "ret", "trap"), trap(name, yes, no)
