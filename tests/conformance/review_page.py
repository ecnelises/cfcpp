"""Render a deterministic, self-contained review from a validated inventory."""
from collections import Counter
from html import escape
from pathlib import Path
from urllib.parse import quote

from evidence import DIFFERENCES, reference_difference
from runner.plan import DRAFTS

REVIEWS = {"implemented": "Implemented", "partial": "Partial", "unimplemented": "Unimplemented",
           "unverified": "Unverified", "known-failure": "Known failure"}
ROLES = {"positive": "Positive", "negative": "Negative", "boundary": "Boundary",
         "difference": "Edition difference"}
FILTERS = {"attention": "Needs attention", "difference": "Edition differences",
           "failure": "Local failures", "reference": "Reference differences",
           **{"ref-" + key: "Reference · " + label for key, label in DIFFERENCES.items()},
           "upstream": "Pinned examples", "probe": "Feature probes",
           "unmeasured": "Missing local results"}
BAD = {"ERROR", "FAIL", "XPASS", "DIFF"}


def totals(counts):
    measured = sum(n for key, n in counts.items() if key not in ("UNMEASURED", "SKIP"))
    if not measured:
        return "Skipped" if counts.get("SKIP") else "Unmeasured"
    return f'{counts.get("PASS", 0):,} / {measured:,} pass'


def audit_counts(counts):
    """Show skips and differences explicitly, including profiles with no passes."""
    if not counts or not sum(counts.values()):
        return "No observations"
    details = []
    for keys, label in [(("FAIL", "DIFF"), "different"), (("ERROR",), "errors"),
                        (("XFAIL",), "expected failures"), (("XPASS",), "unexpected passes"),
                        (("SKIP",), "skipped"), (("UNMEASURED",), "unmeasured")]:
        count = sum(counts.get(key, 0) for key in keys)
        if count:
            text = f"{count:,} {label}"
            details.append(f'<b class="bad">{text}</b>' if BAD.intersection(keys) else text)
    caption = f'<small>{" · ".join(details)}</small>' if details else ""
    return f'{counts.get("PASS", 0):,} pass{caption}'


def flags(edition):
    """Keep all conditions attached to the same edition when filtering."""
    found = set()
    for case in edition["evidence"]:
        if case["role"] == "difference":
            found.add("difference")
        if case["vm_O0"] == "UNMEASURED":
            found.add("unmeasured")
        if case["vm_O0"] in BAD:
            found.update(("attention", "failure"))
        for profile, obs in case.get("comparison", {}).items():
            if obs["status"] in BAD:
                found.update(("attention", "failure" if profile == "cfcpp" else "reference"))
                if profile != "cfcpp" and (kind := reference_difference(obs)):
                    found.add("ref-" + kind)
    if edition.get("upstream"):
        found.add("upstream")
        if any(item["status"] in BAD for item in edition["upstream"]):
            found.add("attention")
    if probe := edition.get("translation_probe"):
        found.add("probe")
        if probe["needs_review"]:
            found.add("attention")
    if edition["review"] == "known-failure":
        found.add("attention")
    return sorted(found)


def expectation(value):
    if "code" in value:
        diagnostic = escape(value["code"]) + f' · line {int(value["line"])}'
        if "behavior" in value:
            diagnostic += " · IFNDR"
        return diagnostic
    if "result" in value:
        return f'Return {int(value["result"])}'
    if value.get("mode") == "constexpr":
        return "Constant evaluation"
    return "Translate"


def verdict(status):
    color = "bad" if status in BAD else "good" if status == "PASS" else "muted"
    return f'<b class="{color}">{escape(status)}</b>'


def comparison(profiles):
    grouped = {}
    for profile, item in profiles.items():
        status = item["status"]
        note = ""
        diagnostic = item.get("reference_diagnostic") or {}
        if status in BAD:
            cause = diagnostic.get("match") or item.get("code")
            if not cause and profile != "cfcpp":
                cause = DIFFERENCES.get(reference_difference(item))
            if cause:
                note = " · " + cause
        grouped.setdefault((status, note), []).append(profile)
    return "".join(f'<small>{escape(", ".join(names))} {verdict(status)}{escape(note)}</small>'
                   for (status, note), names in grouped.items())


def result(item, external):
    outcome = item["status"] if external else item["vm_O0"]
    content = f'<span>{expectation(item["expected"])}</span>'
    if external:
        content += f'<small>Upstream {verdict(outcome)}</small>'
        if item.get("code"):
            content += f'<small>{escape(item["code"])} · line {escape(str(item["line"]))}</small>'
    else:
        content += f'<small>VM -O0 {verdict(outcome)}</small>'
        content += comparison(item.get("comparison", {}))
    return content


def cell(year, content):
    return (f'<div class="datum" data-year="{year}"><span class="mobile">C++{year}</span>'
            f'{content or "—"}</div>')


def summary(year, edition):
    if not edition:
        return f'<span class="state missing" data-year="{year}">—</span>'
    support = edition["review"]
    hints = flags(edition)
    n = len(edition["evidence"])
    if n:
        counts = Counter(item["vm_O0"] for item in edition["evidence"])
        detail = totals(counts)
        if detail == "Unmeasured":
            detail = f'{n} unmeasured fixture{"s" if n > 1 else ""}'
        elif counts["UNMEASURED"]:
            detail += f' · {counts["UNMEASURED"]} unmeasured'
    else:
        detail = "Feature probe" if "probe" in hints else "No fixture"
    if "attention" in hints:
        detail += ' <b class="bad">· Review</b>'
    return (f'<span class="state" data-year="{year}" data-review="{support}" '
            f'data-flags="{" ".join(hints)}"><span class="mobile">C++{year}</span>'
            f'<span class="label">{REVIEWS[support]}</span><small>{detail}</small></span>')


def row(title, columns, kind="entry"):
    return (f'<div class="grid {kind}"><div>{title}</div>'
            + "".join(cell(y, columns.get(y)) for y in DRAFTS) + '</div>\n')


def link(year, label, number):
    uri = f'https://timsong-cpp.github.io/cppwp/{DRAFTS[year]}/{quote(label, safe=".")}'
    return f'<a href="{uri}">{DRAFTS[year].upper()} §{escape(str(number))}</a>'


def requirement(name, rule, purposes):
    anchor = "claim-" + quote(name, safe="-_.")
    title = (f'<span class="what"><small><strong>[{escape(rule["clause"])}]</strong>'
             f' · {escape(name)}</small>{escape(rule["claim"])}</span>')
    editions = {year: rule["editions"].get(f"c++{year}") for year in DRAFTS}
    cells = "".join(summary(y, item) for y, item in editions.items())
    yield (f'<details class="claim" id="{anchor}">'
           f'<summary class="grid">{title}{cells}</summary><div class="evidence">\n')
    clauses, examples, pins, probes = {}, {}, {}, {}
    for year, data in editions.items():
        if not data:
            continue
        clauses[year] = link(year, rule["clause"], data["number"])
        for item in data["evidence"]:
            key = (item["role"], item["id"])
            examples.setdefault(key, {})[year] = result(item, False)
        for item in data.get("upstream", []):
            key = (item["suite"], item["profile"], item["id"])
            pins.setdefault(key, {})[year] = result(item, True)
        if probe := data.get("translation_probe"):
            diag = probe.get("diagnostic", {})
            action = '<small class="bad">Recheck this claim</small>' if probe["needs_review"] else ""
            probes[year] = ("Accepted" if probe["accepted"] else
                            f'{escape(diag["code"])} · line {int(diag["location"]["line"])}') + action
    yield row(f'<a class="permalink" href="#{anchor}">Link to claim</a>', clauses, "heading")
    if probes:
        yield row("<strong>Feature probe</strong>", probes)
        yield f'<pre><code>{escape(rule["probe"]["source"].strip())}</code></pre>'
    for (role, path), columns in examples.items():
        title = (f'<small class="role">{ROLES[role]}</small><code>{escape(path)}</code>'
                 f'<small>{escape(purposes.get(path, ""))}</small>')
        yield row(title, columns)
    for (suite, profile, path), columns in pins.items():
        yield row(f'<small class="role">{escape(suite)} · {escape(profile)}</small>'
                  f'<code>{escape(path)}</code>', columns)
    if not (examples or pins or probes):
        yield '<p>No linked example or feature probe.</p>'
    yield '</div></details>\n'


def overview(report):
    yield '<div class="overview">'
    for year in DRAFTS:
        info = report["editions"][f"c++{year}"]
        headers = info["headers"]
        claims = info["requirement_counts"]
        checked = sum(claims.values())
        statuses = info["vm_O0"]
        facts = [
            ("Claims reviewed", f"{checked:,}"),
            ("Labels referenced", f'{info["referenced"]:,} / {info["indexed"]:,}'),
            ("Headers accepted", f'{headers["accepted"]} / {headers["total"]}'),
            ("Observed VM -O0", totals(statuses)),
            ("Fixtures unmeasured", f'{statuses.get("UNMEASURED", 0):,}'),
        ]
        yield (f'<section><h2>C++{year} <small>{DRAFTS[year].upper()}</small></h2>'
               f'<div class="bar" aria-hidden="true">')
        for status in REVIEWS:
            percent = claims.get(status, 0) * 100 / max(checked, 1)
            yield f'<span data-review="{status}" style="width:{percent:.4f}%"></span>'
        yield '</div><dl>'
        for label, value in facts:
            yield f'<dt>{label}</dt><dd>{value}</dd>'
        yield '</dl></section>\n'
    yield '</div><div class="legend">'
    for status, title in REVIEWS.items():
        yield f'<span class="label" data-review="{status}">{title}</span>'
    yield '</div>\n'


def options(values):
    return "".join(f'<option value="{value}">{text}</option>' for value, text in values.items())


def controls():
    years = {y: f"C++{y}" for y in DRAFTS}
    yield ('<form id="filters" hidden><label>Find a claim'
           '<input type="search" name="query" placeholder="Clause, fixture or keyword" '
           'autocomplete="off" spellcheck="false"></label>')
    for name, title, prompt, values in (
            ("edition", "Edition", "All editions", years), ("review", "Support", "All states", REVIEWS),
            ("focus", "Evidence", "All evidence", FILTERS)):
        yield (f'<label>{title}<select name="{name}"><option value="">{prompt}</option>'
               f'{options(values)}</select></label>')
    yield '<button type="reset">Reset</button></form>\n'


def coverage(data):
    def rate(metric):
        hit, total = metric["covered"], metric["count"]
        if not total:
            return "No mapped sites"
        return f'{hit:,} / {total:,} · {100 * hit / total:.1f}%'

    def line(label, totals):
        return (f'<tr><th scope="row">{escape(label)}</th><td>{rate(totals["lines"])}</td>'
                f'<td>{rate(totals["branches"])}</td></tr>')

    metrics = data["combined"]
    yield ('<details class="meta"><summary>Compiler source coverage</summary>'
           f'<p>Selection · {escape(data["selection"])} · {escape(data["targets"])} · '
           f'{verdict("PASS" if data["strict_pass"] else "FAIL")} in the instrumented build. '
           'The combined totals count overlapping source locations once.</p>')
    if data["filter"]:
        yield f'<pre><code>{escape(data["filter"])}</code></pre>'
    yield ('<table><thead><tr><th scope="col">Suite</th><th scope="col">Lines</th>'
           '<th scope="col">Branches</th></tr></thead><tbody>')
    for suite, info in data["suites"].items():
        yield line(suite, info["totals"])
    yield '</tbody><tfoot>' + line("Combined", metrics) + '</tfoot></table>'
    yield ('<dl class="hashes"><dt>Sources</dt><dd><code>' + escape(data["source_sha256"])
           + '</code></dd><dt>Instrumented compiler</dt><dd><code>'
           + escape(data["instrumented_sha256"]) + '</code></dd></dl></details>\n')


def library_outcome(item):
    phase = {"preprocess": "Preprocess", "translation": "Translate", "vm": "VM"}[item["phase"]]
    lines = [f'{phase} {verdict(item["status"])}']
    if "code" in item:
        lines.append(f'<small>{escape(item["code"])}</small>')
        if item["file"]:
            path = escape(item["file"]).replace("/", "/<wbr>")
            lines.append(f'<small>{path} · {escape(str(item["line"]))}</small>')
    elif item["phase"] == "vm" and "result" in item:
        lines.append(f'<small>Return {escape(str(item["result"]))}</small>')
        for stream in ("stdout", "stderr"):
            if item[stream] != item["expect"].get(stream, ""):
                lines.append(f'<small class="bad">Unexpected {stream}</small>')
    elif "detail" in item:
        lines.append(f'<small>{escape(str(item["detail"]))}</small>')
    control = item["control"]
    language = control["standard"].upper()
    lines.append(f'<small>Host {language} {verdict(control["status"])}</small>')
    return "".join(lines)


def consumers(libraries):
    yield ('<details class="meta"><summary>Third-party libraries</summary>'
           '<p>Each row checks one consumer. The host checks syntax in the base language. '
           'VM runs also check the return value and both output streams. '
           'A dash marks an unmeasured configuration.</p>')
    compilers = {}
    experiments = []
    yield row("<strong>Library and profile</strong>", {y: f"C++{y}" for y in DRAFTS}, "heading")
    for name, profiles in sorted(libraries.items()):
        for profile, observations in sorted(profiles.items(), key=lambda p: (p[0] != "consumer", p[0])):
            item = next(iter(observations.values()))
            revision = escape(item["revision"])
            label = {"json": "nlohmann/json", "catch2": "Catch2"}.get(name, name)
            title = (f'<strong>{escape(label)} {revision}</strong><small>{escape(profile)}</small>'
                     f'<small>Target · {expectation(item["expect"])}</small>')
            for flag in item["flags"]:
                title += f'<small><code>{escape(flag)}</code></small>'
            if item["adapted"]:
                title += '<small>Adapted source</small>'
            for entry in observations.values():
                control = entry["control"]["compiler"]
                compilers[control["sha256"]] = control["version"]
            if "future" in observations:
                entry = observations["future"]
                resolution = escape(", ".join(entry["resolutions"]))
                experiments.append(row(title + f"<small>{resolution}</small>",
                                       {26: library_outcome(entry)}))
            else:
                yield row(title, {y: library_outcome(observations[f"c++{y}"])
                                  for y in DRAFTS if f"c++{y}" in observations})
    if experiments:
        yield row("<strong>Experiments</strong>", {26: "Based on C++26"}, "heading")
        yield from experiments
    for fingerprint, version in sorted(compilers.items()):
        yield (f'<p>Host · {escape(version)}</p><dl class="hashes"><dt>SHA-256</dt>'
               f'<dd><code>{escape(fingerprint)}</code></dd></dl>')
    yield '</details>\n'


def metadata(report):
    yield '<details class="meta"><summary>Measurement details</summary>'
    yield '<p>Review states apply to the claim as written. Clause references, header checks and '
    yield 'observed passes measure different things. A shared fixture can support several claims. '
    yield 'IFNDR means ill-formed with no diagnostic required. Draft links open on the web.</p>'
    yield row("<strong>Reviewed claims</strong>", {y: f"C++{y}" for y in DRAFTS}, "heading")
    for status, label in REVIEWS.items():
        yield row(label, {year: str(report["editions"][f"c++{year}"]["requirement_counts"].get(status, 0))
                          for year in DRAFTS})
    if pinned := report.get("upstream", {}).get("editions"):
        yield '<h3>Pinned tests</h3>'
        yield row("Suite and profile", {y: f"C++{y}" for y in DRAFTS}, "heading")
        for suite in sorted({s for entry in pinned.values() for s in entry}):
            yield row(escape(suite), {
                y: audit_counts(pinned.get(f"c++{y}", {}).get(suite, {})) for y in DRAFTS})
    if comparison := report.get("differential"):
        yield '<h3>Comparison profiles</h3>'
        yield row("Reference and mode", {y: f"C++{y}" for y in DRAFTS}, "heading")
        for name, profile in comparison["profiles"].items():
            if name == "cfcpp":
                yield f'<p>Matched cfcpp comparisons · {totals(profile["counts"])}</p>'
                continue
            by_year = {}
            for year in DRAFTS:
                data = profile.get("editions", {}).get(f"c++{year}", {})
                counts = data.get("counts", {})
                if counts:
                    features = profile.get("reference_features", {}).get(str(year), {})
                    version = features.get("__cplusplus")
                    macro = f" · {int(version)}L" if version else ""
                    breakdown = data.get("differences", {})
                    reasons = "".join(f"<small>{label} · {breakdown[kind]:,}</small>"
                                      for kind, label in DIFFERENCES.items() if kind in breakdown)
                    by_year[year] = (f'{audit_counts(counts)}{reasons}'
                                     f'<small>{escape(data.get("mode", ""))}{macro}</small>')
                else:
                    by_year[year] = ("Unmeasured" if profile["status"] == "measured"
                                     else escape(profile["status"]))
            yield row(f'<strong>{escape(name)}</strong>'
                      f'<small>{escape(profile.get("reference", ""))}</small>', by_year)
    yield '<h3>Snapshot checksums · SHA-256</h3><dl class="hashes">'
    hashes = report["snapshot_sha256"]
    for label, value in [("Review list", report["requirements_sha256"]),
                         ("Compiler", hashes["tools"]["cfcpp"]), ("Library", hashes["library"]),
                         ("Fixtures", hashes["cases"])]:
        yield f'<dt>{label}</dt><dd><code>{escape(value)}</code></dd>'
    yield '</dl></details>\n'


def render(report, cases):
    """Use static markup for the full matrix. Filtering is an optional enhancement."""
    css = Path(__file__).with_suffix(".css").read_text(encoding="utf-8")
    js = Path(__file__).with_suffix(".js").read_text(encoding="utf-8")
    purposes = {case.id: case.purpose for case in cases}
    rules = report["requirements"]
    yield ('<!doctype html>\n<html lang="en"><head><meta charset="utf-8">'
           '<meta name="viewport" content="width=device-width,initial-scale=1">'
           '<meta name="referrer" content="no-referrer">'
           '<title>C++ standards review · cfcpp</title>'
           f'<style>{css}</style></head><body id="top"><main>\n')
    yield ('<header><p class="brand">cfcpp <span>/</span> Standards audit</p>'
           '<h1>C++ standards review</h1>'
           f'<p>{len(rules):,} reviewed requirements across three editions. '
           'Each assessment covers the stated claim. Passing examples do not measure full conformance.</p>'
           '</header>\n')
    yield from overview(report)
    yield from metadata(report)
    if libraries := report.get("upstream", {}).get("libraries"):
        yield from consumers(libraries)
    if "coverage" in report:
        yield from coverage(report["coverage"])
    yield '<section id="matrix" aria-label="Support matrix">'
    yield from controls()
    yield (f'<div class="grid headings"><h2>Requirements <span id="counter" role="status">'
           f'{len(rules)}</span></h2>')
    for year in DRAFTS:
        yield f'<strong data-year="{year}">C++{year}</strong>'
    yield '</div><p id="none" hidden>No claims match these filters.</p>\n'
    for name, rule in sorted(rules.items(), key=lambda pair: (pair[1]["clause"], pair[0])):
        yield from requirement(name, rule, purposes)
    yield '</section><footer><a href="#top">Back to top</a></footer>'
    yield f'</main><script>{js}</script></body></html>\n'
