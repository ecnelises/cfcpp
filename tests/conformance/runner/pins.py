"""Observations shared by the external runner and the standards inventory."""
from hashlib import sha256
import re

from .plan import DRAFTS, require


def profiles(pin):
    result = {"original": ()}
    if "support" in pin:
        result["intrin-declaration"] = ("compat",)
    return result


def expectation(test):
    expected = {k: test[k] for k in ("code", "line", "check", "result") if k in test}
    require(expected == {"check": True} or
            (set(expected) == {"code", "line"} and test["code"].startswith("E.")
             and type(test["line"]) is int and test["line"] > 0) or
            (set(expected) == {"result"} and type(test["result"]) is int),
            f"{test['path']}: expected a single observation")
    return expected


def consumer_profiles(name, pin):
    """Use the same definitions for the reference translation and VM job."""
    profiles = pin.get("profiles", {})
    require("consumer" not in profiles, f"{name}: duplicate default profile")
    for profile, case in {"consumer": pin, **profiles}.items():
        if profile != "consumer" and "implementation" in case:
            require(case["implementation"] is True and name == "catch2"
                    and profile in ("amalgamated", "amalgamated-fence")
                    and pin.get("implementation", "").endswith("/catch_amalgamated.cpp"),
                    f"{name}: unexpected implementation profile")
            if profile == "amalgamated-fence":
                require(re.fullmatch("[0-9a-f]{64}", case.get("adapted_sha256", "")),
                        f"{name}: missing adapter digest")
            else:
                require("adapted_sha256" not in case, f"{name}: changed original profile")
        if "resolution" in case:
            issue = case["resolution"]
            require(profile != "consumer" and isinstance(issue, str)
                    and re.fullmatch(r"CWG[0-9]+-[0-9]{8}", issue),
                    f"{name}: expected a dated issue in a separate profile")
        definitions = case.get("defines", [])
        names = set()
        for definition in definitions:
            require(isinstance(definition, str) and re.fullmatch(r"[A-Za-z_]\w*=[0-9]+", definition),
                    f"{name}: expected an integer macro definition")
            key = definition.partition("=")[0]
            require(key not in names, f"{name}: duplicate definition {key}")
            names.add(key)
        expected = {"check": True}
        if "result" in case:
            require(type(case["result"]) is int, f"{name}: invalid VM result")
            expected = {"result": case["result"]}
        if "arguments" in case:
            args = case["arguments"]
            require("result" in case and isinstance(args, list) and args
                    and all(isinstance(arg, str) and "\0" not in arg for arg in args),
                    f"{name}: invalid VM arguments")
            expected["arguments"] = args
        if "stdout" in case:
            require("result" in case and isinstance(case["stdout"], str),
                    f"{name}: invalid VM stdout")
            expected["stdout"] = case["stdout"]
        yield profile, ["-D" + d for d in definitions], expected


def consumer_source(data, name, implementation):
    source = (data / (name + ".cpp")).read_bytes()
    if implementation:
        source = (data / "catch2-implementation.cpp").read_bytes() + source
    return source


def consumer_jobs(name, pin, data, years, *, implementations, experiments):
    """Describe complete input rows for both the runner and the offline report reader."""
    for profile, flags, expected in consumer_profiles(name, pin):
        case = pin.get("profiles", {}).get(profile, {})
        issue = case.get("resolution")
        if issue and (not experiments or 26 not in years):
            continue
        implementation = case.get("implementation", False)
        if implementation and not implementations:
            continue
        if profile == "template-macro-renamed":
            headers = case["adapted_sha256"]
        else:
            headers = case["headers_sha256"] if implementation else pin["headers_sha256"]
        require(re.fullmatch("[0-9a-f]{64}", headers), f"{name}: invalid include tree digest")
        source = consumer_source(data, name, implementation)
        fingerprint = sha256(source).hexdigest()
        for year in ([26] if issue else years):
            mode = ({"standard": "future", "base_standard": "c++26", "resolutions": [issue]}
                    if issue else {"standard": f"c++{year}"})
            yield year, dict(suite="library", profile=profile, id=name, revision=pin["revision"],
                             **mode, draft=DRAFTS[year], source_sha256=fingerprint,
                             headers_sha256=headers, flags=flags, expect=expected)
