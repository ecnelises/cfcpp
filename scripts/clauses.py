#!/usr/bin/env python3
"""Pin the clause labels and numbering of the selected C++ draft snapshots."""
import argparse
import hashlib
import html
from pathlib import Path
import re
from urllib.request import urlopen

ROOT = Path(__file__).resolve().parents[1]
DEST = ROOT / "tests/conformance/clauses.tsv"
DRAFTS = ("n4861", "n4950", "n5050")
ROW = re.compile(r"<a class='secnum'[^>]*>([^<]+)</a>(?:(?!</h[1-9]>).)*?"
                 r"<a class='(?:unfolded_)?abbr_ref' href='([^']*)'", re.S)


def table(cache):
    index, hashes = {}, []
    for i, draft in enumerate(DRAFTS):
        url = f"https://timsong-cpp.github.io/cppwp/{draft}/"
        if cache:
            data = (cache / f"{draft}-index.html").read_bytes()
        else:
            with urlopen(url, timeout=45) as stream:
                data = stream.read()
        digest = hashlib.sha256(data).hexdigest()
        hashes.append(f"# {draft} {url} sha256={digest}")
        clauses = ROW.findall(data.decode("utf-8"))
        if len(clauses) < 2000:
            raise ValueError(f"unexpected contents in {draft} index")
        for raw, label in clauses:
            number = html.unescape(raw).strip().split()[-1]
            if not re.fullmatch(r"[A-Z0-9]+(?:\.[0-9]+)*", number) or "\t" in label:
                raise ValueError((draft, label, raw))
            slots = index.setdefault(label, ["-"] * len(DRAFTS))
            if slots[i] != "-":
                raise ValueError(f"duplicate {label} in {draft}")
            slots[i] = number
        print(draft, len(clauses), digest)
    if index["vector.modifiers"] != ["22.3.11.5", "24.3.11.5", "23.3.13.5"]:
        raise ValueError("unexpected numbering of [vector.modifiers]")
    rows = ["\t".join(["label", *DRAFTS])]
    rows.extend("\t".join([label, *nums]) for label, nums in sorted(index.items()))
    return "\n".join(hashes + rows) + "\n"


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--cache", type=Path)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    contents = table(args.cache)
    if args.check:
        if contents != DEST.read_text():
            raise SystemExit("pinned clause index differs")
    else:
        DEST.write_text(contents, encoding="utf-8")
