"""Compare formatted UTF-8 prefixes and debug escapes with the Unicode database."""
from argparse import ArgumentParser
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
from unicode_data import database, fields, interval  # noqa: E402


def samples(db, output):
    masks = bytearray(0x110000)
    for name in ("EastAsianWidth", "extracted/DerivedGeneralCategory", "DerivedCoreProperties"):
        for span, prop, *_ in fields(db, name):
            if name == "EastAsianWidth" and prop in ("F", "W"):
                bit = 1
            elif ((name.endswith("GeneralCategory") and prop[0] in "CZ")
                  or prop == "Grapheme_Extend"):
                bit = 2
            else:
                continue
            a, b = interval(span)
            for cp in range(a, b + 1):
                masks[cp] |= bit
    masks[32] = 0
    masks[34] = masks[92] = 2
    for a, b in ((0x4dc0, 0x4e00), (0x1f300, 0x1f600), (0x1f900, 0x1fa00)):
        for cp in range(a, b):
            masks[cp] |= 1
    output.write(masks)
    count = 0
    for row, in fields(db, "auxiliary/GraphemeBreakTest"):
        clusters = [[int(n, 16) for n in part.split("×")]
                    for part in row.split("÷") if part.strip()]
        points = [cp for cluster in clusters for cp in cluster]
        ends = [0]
        for group in clusters:
            if masks[group[0]] & 1:
                ends.append(ends[-1])
            ends.append(ends[-1] + len(group))
        for width, length in enumerate(ends):
            values = [len(points), width, length, *points]
            output.write((" ".join(map(str, values)) + "\n").encode("ascii"))
            count += 1
    return count


def main():
    cli = ArgumentParser(description=__doc__)
    cli.add_argument("--archive", type=Path)
    cli.add_argument("--compiler", type=Path, default=ROOT / "build/bin/cfcpp")
    args = cli.parse_args()
    with TemporaryDirectory() as temp:
        data = Path(temp) / "samples"
        with database(args.archive) as db, data.open("wb") as output:
            count = samples(db, output)
        expected = f"{0x110000 - 2048} scalar values\n{count} prefixes\n"
        exe = Path(temp) / "width"
        for opt in ("-O0", "-O2"):
            subprocess.run([args.compiler, "-std=c++23", opt,
                            ROOT / "tests/programs/format_unicode.cpp", "-o", exe], check=True)
            with data.open("rb") as stream:
                result = subprocess.run([exe], stdin=stream, capture_output=True, timeout=180)
            print(opt, result.stdout.decode(errors="replace").strip(), flush=True)
            if result.returncode or result.stdout != expected.encode():
                raise SystemExit(result.stderr.decode(errors="replace") or 1)


if __name__ == "__main__":
    main()
