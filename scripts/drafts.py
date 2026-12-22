#!/usr/bin/env python3
"""Rebuild the offline header inventory from timsong-cpp/cppwp's DIS snapshots."""
from argparse import ArgumentParser
from html.parser import HTMLParser
from pathlib import Path
import hashlib
import json
import re
from urllib.request import urlopen


class Tables(HTMLParser):
    def __init__(self):
        super().__init__()
        self.tables = []
        self.active = False

    def handle_starttag(self, tag, attrs):
        if tag == "table":
            self.tables.append([])
            self.active = True

    def handle_endtag(self, tag):
        if tag == "table":
            self.active = False

    def handle_data(self, data):
        if self.active:
            self.tables[-1].append(data)

    def headers(self, table):
        text = "".join(self.tables[table]).replace("\xad", "").replace("\u200b", "")
        return sorted(set(re.findall(r"<([a-z0-9_.]+)>", text)))


def generate(cache):
    drafts = {}
    for year, draft in [(20, "n4861"), (23, "n4950"), (26, "n5050")]:
        root = "https://timsong-cpp.github.io/cppwp/" + draft + "/"
        item = {"draft": draft, "url": root, "sources": {}}
        drafts[f"c++{year}"] = item
        for file, clause in [("headers", "headers"),
                             ("c_headers", "depr.c.headers" if year == 20 else "support.c.headers")]:
            data = ((cache / f"{draft}-{file}").read_bytes() if cache
                    else urlopen(root + clause, timeout=30).read())
            item["sources"][clause] = hashlib.sha256(data).hexdigest()
            parser = Tables()
            parser.feed(data.decode("utf-8"))
            if file == "headers":
                item["cpp"] = parser.headers(0)
                item["cxx_wrappers"] = parser.headers(1)
            else:
                item["c_interop"] = parser.headers(0)
        assert {"algorithm", "new", "type_traits", "vector"} <= set(item["cpp"])
        assert {"stddef.h", "stdint.h"} <= set(item["c_interop"])
        print(draft, *(f"{k}={len(item[k])}" for k in ("cpp", "cxx_wrappers", "c_interop")))
    return json.dumps(drafts, indent=2, sort_keys=True) + "\n"


if __name__ == "__main__":
    parser = ArgumentParser()
    parser.add_argument("--cache", type=Path)
    parser.add_argument("--output", type=Path, default=Path("lib/drafts.json"))
    options = parser.parse_args()
    options.output.write_text(generate(options.cache), encoding="utf-8")
