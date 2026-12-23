#!/usr/bin/env python3
"""Check the Unicode engine against UCD source records and UAX #15 test data."""
import argparse
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from unicode_data import database, fields, interval, tables  # noqa: E402


def records(ucd, out):
    flags = bytearray(b"4" * 0x110000)
    for filename in ["DerivedCoreProperties", "DerivedNormalizationProps"]:
        for row in fields(ucd, filename):
            if row[1] == "XID_Start":
                mask = 1
            elif row[1] == "XID_Continue":
                mask = 2
            elif row[1:] == ["NFC_QC", "N"]:
                mask = -4
            else:
                continue
            first, last = interval(row[0])
            for cp in range(first, last + 1):
                flags[cp] += mask
    flags[ord("_")] |= 1
    print("properties", flags.decode("ascii"), file=out)
    for span, pattern in fields(ucd, "extracted/DerivedName"):
        first, last = interval(span)
        for cp in range(first, last + 1):
            print("name", cp, pattern.replace("*", f"{cp:04X}"), file=out)
    for point, alias, kind in fields(ucd, "NameAliases"):
        valid = kind in {"correction", "control", "alternate"}
        print("name", int(point, 16) if valid else -1, alias, file=out)
    for wrong in [" GRINNING FACE", "Grinning Face", "CJK UNIFIED IDEOGRAPH-04E00",
                  "CJK UNIFIED IDEOGRAPH-4e00", "CJK UNIFIED IDEOGRAPH-D800",
                  "HANGUL SYLLABLE GA ", "LATIN  SMALL LETTER I", ""]:
        print("name", -1, wrong, file=out)
    for row in fields(ucd, "NormalizationTest"):
        if row[0].startswith("@"):
            continue
        # The required NFC outputs for columns 1..5 are 2, 2, 2, 4, 4.
        for i, target in enumerate((1, 1, 1, 3, 3)):
            print("nfc", int(row[i] == row[target]), row[i], file=out)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--archive", type=Path)
    cli.add_argument("probe", type=Path)
    args = cli.parse_args()
    with database(args.archive) as ucd, tempfile.TemporaryFile("w+", encoding="ascii") as stream:
        tables(ucd, check=True)
        records(ucd, stream)
        stream.seek(0)
        subprocess.run([args.probe.resolve()], stdin=stream, check=True)


if __name__ == "__main__":
    main()
