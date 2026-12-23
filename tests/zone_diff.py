#!/usr/bin/env python3
"""Compare the embedded target time zones with Python's TZif reader."""
from argparse import ArgumentParser
from datetime import datetime, timedelta, timezone
from io import BytesIO
from pathlib import Path
from shutil import which
import subprocess
import sys
from tempfile import TemporaryDirectory
from zoneinfo import ZoneInfo

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
from zone_data import compile_zones, times_and_tail

UTC = timezone.utc
EPOCH = datetime(1970, 1, 1)


def fields(zone, second):
    value = datetime.fromtimestamp(second, UTC).astimezone(zone)
    return (int(value.utcoffset().total_seconds()), round(value.dst().total_seconds()/60),
            value.tzname())


def future(zone, year):
    # Discover dates independently of the transition-rule encoding.
    start = int(datetime(year, 1, 1, tzinfo=UTC).timestamp())
    end = int(datetime(year+1, 1, 1, tzinfo=UTC).timestamp())
    prev = fields(zone, start)
    for right in range(start + 7*86400, end, 7*86400):
        current = fields(zone, right)
        if current != prev:
            left = right - 7*86400
            while right - left > 1:
                mid = (right + left)//2
                if fields(zone, mid) == prev:
                    left = mid
                else:
                    right = mid
            yield right
        prev = current


def samples(data, name):
    zone = ZoneInfo.from_file(BytesIO(data), key=name)
    stamps, tail = times_and_tail(data)
    extra = set()
    if "," in tail:
        for year in (2038, 2099, 2100, 2399, 2400, 9998):
            extra.update(future(zone, year))
    for t in (-5364662400, -1, 0, 1893456000, 16725225600):
        yield t, 0, t, 0
    for t in sorted(set(stamps) | extra):
        before, after = fields(zone, t-1), fields(zone, t)
        low, high = sorted((t+before[0], t+after[0]))
        # Test both boundaries of gaps and overlaps in local time as
        # well as the adjacent UTC ticks on the global timeline.
        for when, boundary, wall in ((t-1, 2, low-1), (t, 1, low),
                                     (t, 1, high-1), (t+1, 0, high)):
            yield when, boundary if before != after else 0, wall, t


def trials(output, zones):
    count = 0
    for i, (name, data) in enumerate(zones.items()):
        zone = ZoneInfo.from_file(BytesIO(data), key=name)
        for t, boundary, wall, change in samples(data, name):
            instant = EPOCH + timedelta(seconds=wall)
            a = int(instant.replace(tzinfo=zone, fold=0).utcoffset().total_seconds())
            b = int(instant.replace(tzinfo=zone, fold=1).utcoffset().total_seconds())
            status = 0 if a == b else 1 if a < b else 2
            print(i, t, *fields(zone, t), boundary, wall, status, a, b, change, file=output)
            count += 1
    return count


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default=ROOT / "build/bin/cfcpp", type=Path)
    parser.add_argument("--archive", type=Path)
    parser.add_argument("--zic", default=which("zic") or "/usr/sbin/zic")
    args = parser.parse_args()
    with TemporaryDirectory() as temp:
        work = Path(temp)
        zones, _ = compile_zones(args.archive, work, args.zic)
        path = work / "samples"
        with path.open("w") as f:
            count = trials(f, zones)
        exe = work / "check"
        for opt in ("-O0", "-O2"):
            subprocess.run([args.compiler, "-std=c++20", opt,
                            ROOT / "tests/programs/zone_intervals.cpp", "-o", exe], check=True)
            with path.open() as f:
                result = subprocess.run([exe], stdin=f, stdout=subprocess.PIPE, text=True, timeout=120)
            print(opt, result.stdout.strip(), flush=True)
            if result.returncode or result.stdout != f"{count} samples across {len(zones)} zones\n":
                raise SystemExit(1)


if __name__ == "__main__":
    main()
