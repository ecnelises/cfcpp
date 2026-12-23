"""Check chrono parsers over one Gregorian cycle with Python calendar data."""
from argparse import ArgumentParser
from datetime import date, datetime, timedelta
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory


ROOT = Path(__file__).resolve().parents[1]
DAYS = 146097


def samples(output):
    start = date(1800, 1, 1)
    epoch = date(1970, 1, 1)
    for i in range(DAYS):
        d = start + timedelta(days=i)
        year, week, weekday = d.isocalendar()
        ordinal = (d - date(d.year, 1, 1)).days + 1
        uniform = d.strftime("%Y-%U-%w;%Y-%W-%w")
        seconds = 15485863 * i % 86400
        offset = (i * 239 % 105 - 48) * 15
        stamp = datetime(d.year, d.month, d.day, microsecond=123456)
        wall = stamp + timedelta(seconds=seconds, minutes=offset)
        sign = "-" if offset < 0 else "+"
        hours, minutes = divmod(abs(offset), 60)
        text = (f"{d.year}-{ordinal:03};{year}-{week:02}-{weekday};{uniform};"
                f"{wall.isoformat()}{sign}{hours:02}:{minutes:02}")
        print((d - epoch).days * 86400 + seconds, text, file=output)


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, default=ROOT / "build/bin/cfcpp")
    args = parser.parse_args()
    with TemporaryDirectory() as temp:
        path = Path(temp) / "samples"
        with path.open("w") as f:
            samples(f)
        exe = Path(temp) / "parse"
        for opt in ("-O0", "-O2"):
            subprocess.run([args.compiler, "-std=c++20", opt,
                            ROOT / "tests/programs/chrono_parse.cpp", "-o", exe], check=True)
            with path.open() as f:
                result = subprocess.run([exe], stdin=f, stdout=subprocess.PIPE, text=True, timeout=180)
            print(opt, result.stdout.strip(), flush=True)
            if result.returncode or result.stdout != f"{DAYS} dates\n":
                raise SystemExit(1)


if __name__ == "__main__":
    main()
