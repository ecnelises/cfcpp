#!/usr/bin/env python3
"""Generate the target time zone database from an IANA tzdata release."""
from argparse import ArgumentParser
from datetime import datetime, timezone
from hashlib import sha256
from io import BytesIO
from pathlib import Path
import re
from shutil import which
import struct
import subprocess
import tarfile
from tempfile import TemporaryDirectory
from urllib.request import urlopen
from zoneinfo import ZoneInfo

VERSION = "2026f"
URL = f"https://data.iana.org/time-zones/releases/tzdata{VERSION}.tar.gz"
DIGEST = "01b4a91cec5167ed48c11e8ab78f2048cead78ce94b0cafcad0ae8c5a3044d3d"
SOURCES = ("africa", "antarctica", "asia", "australasia", "europe", "northamerica",
           "southamerica", "etcetera", "factory", "backward")
ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT / "lib/c++/include/__cf/zone_data"


def compile_zones(archive, work, zic):
    """Compile only the named public domain data files with the host zic."""
    data = archive.read_bytes() if archive else urlopen(URL, timeout=90).read()
    if sha256(data).hexdigest() != DIGEST:
        raise ValueError("unexpected IANA archive digest")
    names, links = set(), {}
    with tarfile.open(fileobj=BytesIO(data), mode="r:gz") as tz:
        if tz.extractfile("version").read().decode().strip() != VERSION:
            raise ValueError("unexpected IANA release")
        for name in SOURCES:
            source = tz.extractfile(name).read()
            (work / name).write_bytes(source)
            for line in source.decode().splitlines():
                words = line.partition("#")[0].split()
                if words and words[0] == "Zone":
                    names.add(words[1])
                if words and words[0] == "Link":
                    links[words[2]] = words[1]
    directory = work / "zones"
    subprocess.run([zic, "-b", "slim", "-d", directory, *SOURCES], cwd=work, check=True)
    for link, target in links.items():
        if link in names or target not in names:
            raise ValueError(f"unresolved or duplicate zone link {link}")
    return {name: (directory / name).read_bytes() for name in sorted(names)}, links


def times_and_tail(data):
    """Read the 64-bit transition array and POSIX footer (RFC 9636)."""
    def header(pos, width):
        if data[pos:pos+5] not in (b"TZif2", b"TZif3", b"TZif4"):
            raise ValueError("expected a TZif file with 64-bit times")
        universal, standard, leaps, count, types, chars = struct.unpack_from(">6I", data, pos+20)
        length = count*(width+1) + types*6 + chars + leaps*(width+4) + standard + universal
        return count, pos+44+length
    _, start = header(0, 4)
    count, end = header(start, 8)
    transitions = struct.unpack_from(f">{count}q", data, start+44)
    return transitions, data[end:].strip().decode("ascii")


def wall_seconds(s):
    sign = -1 if s.startswith("-") else 1
    parts = [int(n) for n in s.lstrip("+-").split(":")]
    if not 1 <= len(parts) <= 3:
        raise ValueError(f"invalid POSIX time {s}")
    return sign * sum(d * unit for d, unit in zip(parts, (3600, 60, 1)))


def digits(n, width):
    """Fixed-width, big-endian base 64. The lowest digit is ASCII zero."""
    if not 0 <= n < 1 << (6*width):
        raise ValueError(f"out of range {n} at width {width}")
    return "".join(chr(48 + ((n >> (6*i)) & 63)) for i in reversed(range(width)))


def rule(text, previous):
    # Encode the UTC second relative to local midnight on the rule date.
    # This can be negative or exceed a day. Week 5 denotes the last weekday.
    spec, _, hour = text.partition("/")
    if not spec.startswith("M"):
        raise ValueError(f"unhandled POSIX day rule {text}")
    m, w, d = map(int, spec[1:].split("."))
    stamp = wall_seconds(hour or "2") - previous
    return digits(m, 1) + digits(w, 1) + digits(d, 1) + digits(stamp + (1 << 23), 4)


def footer(text, add):
    if "," not in text:
        return ""
    names, start, end = text.split(",")
    name = r"([A-Za-z]+|<[-+0-9A-Za-z]+>)"
    offset = r"([-+0-9:]+)"
    match = re.fullmatch(name + offset + name + offset + "?", names)
    if not match:
        raise ValueError(f"unsupported POSIX zone {text}")
    std, normal, dst, summer = match.groups()
    before = -wall_seconds(normal)
    after = -wall_seconds(summer) if summer else before + 3600
    return (add(before, 0, std.strip("<>")) +
            add(after, after-before, dst.strip("<>")) +
            rule(start, before) + rule(end, after))


def tables(zones, links):
    # The vectors in tzdb are sorted. An alias can store its target index.
    types, rules = {}, {}
    changes, records, aliases = [], [], []
    index = {name: i for i, name in enumerate(zones)}

    def add(offset, save, abbreviation):
        if not 0 < len(abbreviation) <= 6:
            raise ValueError(f"invalid time zone abbreviation {abbreviation}")
        info = (digits(offset + 86400, 3) + digits(round(save/60) + 2048, 2) +
                digits(len(abbreviation), 1) + abbreviation.ljust(6, "_"))
        return digits(types.setdefault(info, len(types)), 2)

    for name, data in zones.items():
        zone = ZoneInfo.from_file(BytesIO(data), key=name)
        transitions, tail = times_and_tail(data)

        def at(second):
            # TZif records the DST flag, but does not give its magnitude.
            # Use ZoneInfo's estimate for the advisory save field.
            ts = datetime.fromtimestamp(second, timezone.utc).astimezone(zone)
            return add(int(ts.utcoffset().total_seconds()), int(ts.dst().total_seconds()), ts.tzname())

        prev = initial = at(transitions[0]-1 if transitions else 0)
        start = len(changes)
        for second in transitions:
            current = at(second)
            if current != prev:
                changes.append(digits(second + (1 << 35), 6) + current)
            prev = current
        spec = footer(tail, add)
        rule_id = rules.setdefault(spec, len(rules)+1) if spec else 0
        # A zic end marker can be years later than the final change.
        # Keep this boundary even if its type matched the preceding one.
        cutoff = digits(transitions[-1] + (1 << 35), 6) if spec else ""
        records.append(digits(len(name), 1) + name + digits(start, 3) +
                       digits(len(changes)-start, 2) + initial + digits(rule_id, 1) + cutoff)
    for name in sorted(links):
        aliases.append(digits(len(name), 1) + name + digits(index[links[name]], 2))
    return {"zones": records, "links": aliases, "transitions": changes,
            "types": list(types), "rules": list(rules)}


def render(blocks):
    yield f"""// Generated by scripts/zone_data.py from IANA tzdata {VERSION} (public domain).
// See docs/chrono.md for the table layout and regeneration command.
#pragma once

namespace std::__cf {{
inline constexpr int zone_count = {len(blocks['zones'])};
inline constexpr int zone_link_count = {len(blocks['links'])};
inline constexpr const char *zone_version = "{VERSION}";

// clang-format off
"""
    for key, rows in blocks.items():
        yield f"inline const char *zone_{key}() {{\n  return\n"
        line = ""
        for row in rows:
            escaped = row.replace("\\", "\\\\").replace("?", "\\?")
            if len(line) + len(escaped) > 86:
                yield f'      "{line}"\n'
                line = ""
            line += escaped
        yield f'      "{line}";\n}}\n'
    yield "// clang-format on\n} // namespace std::__cf\n"


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--archive", type=Path, help="use a local tzdata tarball")
    parser.add_argument("--zic", default=which("zic") or "/usr/sbin/zic")
    parser.add_argument("--output", default=OUTPUT, type=Path)
    args = parser.parse_args()
    with TemporaryDirectory() as temp:
        zones, links = compile_zones(args.archive, Path(temp), args.zic)
        blocks = tables(zones, links)
        args.output.write_text("".join(render(blocks)), encoding="ascii")
        print(VERSION, ", ".join(f"{len(table)} {name}" for name, table in blocks.items()))


if __name__ == "__main__":
    main()
