"""Offline, edition-aware test metadata. Reject ambiguous plans before execution."""
from dataclasses import dataclass
import hashlib
from pathlib import Path
import re
import tomllib

BASE = Path(__file__).resolve().parents[1]
DRAFTS = {20: "n4861", 23: "n4950", 26: "n5050"}
YEARS = tuple(DRAFTS)
VM_MODES = {"vm-ub", "vm-erroneous", "vm-policy"}
MODES = {"diagnose", "constexpr", "accept", "run"} | VM_MODES
# An implementation choice is a separate contract. Keep this list closed
# so arbitrary spellings cannot silently turn off reference execution.
PROFILES = {"constexpr-library-ub": "The constant evaluator rejects modeled library precondition violations",
            "wide-utf8": "Wide streams use UTF-8 as their external encoding",
            "global-c-names": "The selected C++ wrappers expose C typedefs, allocation, numeric conversion, locale, signal and string functions in both namespaces"}
FIELDS = {"reference_requires", "mode", "clauses", "code", "column", "result", "stdin",
          "stdin_hex", "stdout", "stderr", "hosted", "profile", "filesystem_links"}
TAG = re.compile(r"^/\* cf-test\n(.*?)\n\*/\n", re.DOTALL)


@dataclass(frozen=True)
class Case:
    id: str
    path: Path
    sha256: str
    purpose: str
    year: int
    mode: str
    clauses: tuple[str, ...]
    code: str = ""
    line: int = 0
    column: int = 0
    result: int = 0
    stdin: str = ""
    stdout: str = ""
    stderr: str = ""
    hosted: bool = False
    reference_requires: tuple[tuple[str, int], ...] = ()
    units: tuple[tuple[str, str], ...] = ()
    stdin_hex: str = ""
    profile: str = ""
    call_line: int = 0
    filesystem_links: bool = False
    primary_module_token: bool = False

    @property
    def ifndr(self):
        return self.code.startswith("E.odr.ifndr.")

    @property
    def cross_unit(self):
        return self.ifndr or self.code == "E.odr.layout"

    @property
    def reference_line(self):
        return self.call_line or self.line

    @property
    def input_bytes(self):
        return bytes.fromhex(self.stdin_hex) if self.stdin_hex else self.stdin.encode()

    def extra_sources(self):
        return [self.path.parent / name for name, _ in self.units]

    @property
    def uses_modules(self):
        return (any(path.suffix in (".cppm", ".cppu") for path in self.extra_sources())
                or any(c.startswith(("module.", "std.modules", "cpp.import"))
                       for c in self.clauses))


@dataclass(frozen=True)
class Gap:
    phase: str
    code: str
    reason: str
    detail: str


def require(valid, message):
    if not valid:
        raise ValueError(message)


def index(path=BASE / "clauses.tsv"):
    lines = path.read_text(encoding="utf-8").splitlines()
    header = lines[len(DRAFTS)].split("\t")
    require(header == ["label", *DRAFTS.values()], "unrecognized draft index")
    result = {y: {} for y in YEARS}
    for line in lines[len(DRAFTS)+1:]:
        label, *nums = line.split("\t")
        for year, number in zip(YEARS, nums, strict=True):
            if number == "-":
                continue
            require(label not in result[year], f"duplicate clause [{label}]")
            result[year][label] = number
    return result


def editions(data):
    years = data.get("years", list(YEARS))
    require(isinstance(years, list) and years and all(y in YEARS for y in years)
            and len(years) == len(set(years)), "invalid or duplicate language editions")
    return years


def parse_case(path, root, lookup):
    raw = path.read_bytes()
    # Parse metadata in text mode while retaining exact snapshot bytes.
    text = raw.decode("utf-8").replace("\r\n", "\n")
    match = TAG.match(text)
    require(match is not None, "missing cf-test TOML header")
    data = tomllib.loads(match.group(1))
    source = text[match.end():]
    require(source.strip(), "empty source")
    primary_module_token = re.search(r"\bmodule\b", source) is not None
    ident = path.relative_to(root).with_suffix("").as_posix()
    require(re.fullmatch(r"[a-z0-9_-]+(?:/[a-z0-9_-]+)+", ident), "invalid case id")
    purpose = data.get("purpose")
    require(type(purpose) is str and len(purpose.strip()) >= 12, "describe the normative property")
    years = editions(data)
    extra = data.get("units", [])
    require(isinstance(extra, list) and all(isinstance(f, str) for f in extra) and
            len(set(extra)) == len(extra), "invalid or duplicate extra translation unit")
    units = []
    for name in extra:
        require(re.fullmatch(r"(?:[a-z0-9_-]+/)*[a-z0-9_-]+\.(cppm|cppu|cc)", name),
                "extra translation units must use relative .cppm, .cppu or .cc paths")
        unit = path.parent / name
        require(unit.is_file() and unit.resolve().is_relative_to(root.resolve()),
                f"missing or external translation unit: {name}")
        source_bytes = unit.read_bytes()
        require(source_bytes.strip() and not re.search(rb"//\s*cf-(fail|call)\b", source_bytes),
                "place expected failures only in the primary source")
        units.append((name, hashlib.sha256(source_bytes).hexdigest()))
    fields = FIELDS | {"purpose", "years", "units"} | {f"cxx{year}" for year in years}
    require(not (data.keys() - fields), f"unknown fields {sorted(data.keys() - fields)}")
    expected = [i for i, s in enumerate(text.splitlines(), 1)
                if re.search(r"//\s*cf-fail\b", s)]
    calls = [i for i, s in enumerate(text.splitlines(), 1)
             if re.search(r"//\s*cf-call\b", s)]
    require(not calls or (len(calls) == 1 and expected and calls[0] not in expected),
            "use one // cf-call on a distinct caller line with a // cf-fail location")
    variants = []
    checksum = hashlib.sha256(raw).hexdigest()
    for y in years:
        override = data.get(f"cxx{y}", {})
        require(isinstance(override, dict) and override.keys() <= FIELDS, f"invalid cxx{y} fields")
        cfg = {k: v for k, v in data.items() if k in FIELDS} | override
        mode = cfg.pop("mode", None)
        require(mode in MODES, f"invalid mode {mode!r}")
        features = cfg.pop("reference_requires", {})
        require(isinstance(features, dict) and
                all(re.fullmatch(r"__cpp_lib_[a-z0-9_]+", key) and type(value) is int and
                    199000 <= value <= 209912 and 1 <= value % 100 <= 12
                    for key, value in features.items()), "invalid reference feature requirements")
        require(not features or mode not in VM_MODES, "a checked-only case has no reference")
        labels = cfg.pop("clauses", None)
        require(isinstance(labels, list) and labels and len(set(labels)) == len(labels),
                "declare a nonempty list of distinct clause labels")
        for label in labels:
            require(label in lookup[y], f"no [{label}] in {DRAFTS[y]}")
        fields = set()
        if mode == "constexpr":
            require("static_assert" in source, "constexpr case must contain a static_assert")
        if mode == "run":
            fields = {"stdin", "stdin_hex", "stdout", "stderr", "result", "hosted", "profile",
                      "filesystem_links"}
            if "filesystem_links" in cfg:
                require(type(cfg["filesystem_links"]) is bool and cfg.get("hosted") is True and
                        any(label.startswith("fs.") for label in labels),
                        "filesystem_links requires a hosted filesystem case")
            if "profile" in cfg:
                require(isinstance(cfg["profile"], str) and cfg["profile"] in PROFILES,
                        "unknown implementation profile")
            if "stdin_hex" in cfg:
                require("stdin" not in cfg, "choose stdin or stdin_hex")
                require(isinstance(cfg["stdin_hex"], str) and
                        re.fullmatch(r"(?:[0-9a-fA-F]{2})+", cfg["stdin_hex"]),
                        "stdin_hex requires pairs of hexadecimal digits")
            require(type(cfg.get("result")) is int and 0 <= cfg["result"] <= 255,
                    "portable run result must be an explicit integer in [0,255]")
            require(type(cfg.get("hosted", False)) is bool, "hosted must be a boolean")
            require(all(type(cfg.get(k, "")) is str for k in ("stdin", "stdout", "stderr")),
                    "run streams must be exact strings")
        if mode == "diagnose" or mode in VM_MODES:
            fields = {"code", "line", "column"}
            require(len(expected) == 1, "place exactly one // cf-fail marker on the offending line")
            cfg["line"] = expected[0]
            require(type(cfg.get("column", 1)) is int and cfg.get("column", 1) > 0,
                    "invalid diagnostic column")
            code = cfg.get("code", "")
            prefix = {"vm-ub": "E.vm.ub.", "vm-erroneous": "E.vm.erroneous.",
                      "vm-policy": "E.vm."}.get(mode, "E.")
            require(code.startswith(prefix) and len(code) > len(prefix), "missing or invalid diagnostic code")
            require(not code.startswith(("E.driver", "E.input", "E.ir.")),
                    "driver, input and verifier faults cannot satisfy a source diagnostic")
            if calls:
                require(mode == "diagnose" and code == "E.constexpr",
                        "cf-call requires a constant evaluation diagnostic")
                fields.add("call_line")
                cfg["call_line"] = calls[0]
            if code.startswith("E.odr.ifndr.") or code == "E.odr.layout":
                require(units and "basic.def.odr" in labels,
                        "a cross-unit ODR diagnostic needs a peer unit and [basic.def.odr]")
            if mode == "diagnose":
                require(not code.startswith("E.vm."), "diagnose requires a front-end diagnostic")
            if mode == "vm-erroneous":
                require(y >= 26, "erroneous behavior is a C++26 category")
        require(cfg.keys() <= fields, f"irrelevant fields in {mode} case {sorted(cfg.keys()-fields)}")
        variants.append(Case(ident, path, checksum, purpose, y,
                             mode, tuple(labels), units=tuple(units),
                             primary_module_token=primary_module_token,
                             reference_requires=tuple(sorted(features.items())), **cfg))
    require(not expected or any(c.line for c in variants), "unused cf-fail marker")
    return variants


def load_cases(root=BASE / "cases"):
    lookup = index()
    cases = []
    for path in sorted(root.rglob("*.cpp")):
        try:
            cases.extend(parse_case(path, root, lookup))
        except (ValueError, TypeError, AttributeError) as exc:
            raise ValueError(f"{path}: {exc}") from exc
    require(cases, "no test files found")
    return cases, lookup


def load_gaps(cases, path=BASE / "gaps.toml"):
    document = tomllib.loads(path.read_text(encoding="utf-8"))
    require(document.keys() <= {"gap"}, "invalid gap file")
    keys = {(c.id, c.year) for c in cases}
    result = {}
    for rec in document.get("gap", []):
        require(rec.keys() == {"id", "years", "phase", "code", "reason", "detail"}, "invalid gap schema")
        require(rec["phase"] in {"check", "front", "execute"}, "invalid known gap phase")
        require(rec["code"].startswith("E.") and not rec["code"].startswith(
            ("E.input", "E.driver", "E.ir.", "E.vm.limit")), "invalid gap code")
        require(len(rec["detail"]) > 5, "pin the diagnostic detail")
        require(len(rec["reason"]) > 15, "describe the missing implementation")
        for y in editions(rec):
            key = (rec["id"], y)
            require(key in keys and key not in result, f"stale or duplicate gap {key}")
            result[key] = Gap(rec["phase"], rec["code"], rec["reason"], rec["detail"])
    return result
