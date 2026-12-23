"""Black-box EDG reference driver. No EDG code is part of cfcpp."""
import re
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

from .plan import require

# EDG external interface, Diagnostics and Exit Status. Ask the driver not to
# wrap long paths. A context note on the expected line is not a diagnostic.
ERROR = re.compile(rb'^"([^"\n]+)", line (\d+): error #([\d]+(?:-\w+)?):', re.MULTILINE)
DIRECTIVE = re.compile(rb'^"([^"\n]+)", line (\d+): catastrophic error #(35): #error directive:',
                       re.MULTILINE)
NO_HEADER = re.compile(rb'catastrophic error #1696: cannot open source file "([^"\n]+)"')
FAULTS = (b"internal error", b"internal compiler error", b"Compilation aborted.",
          b"Command-line error", b"unrecognized command-line option")


def flags(exe, year, extra):
    # Plain ISO mode and GNU emulation are incompatible. The latter is
    # explicitly requested when the reference uses the host's libstdc++.
    strict = "--strict_gnu" if "--g++" in extra else "--strict"
    return [exe, *extra, f"--c++{year}", strict, "--display_error_number",
            "--no_wrap_diagnostics"]


def translation_flags(extra):
    # With no linker/prelinker pass, the EDG default 'none' can leave
    # odr-used non-inline template bodies unchecked. Respect explicit modes.
    explicit = any(arg == "--instantiate" or arg.startswith("--instantiate=")
                   or re.fullmatch(r"-t(none|used|all|local)?", arg)
                   for arg in extra)
    return ["--no_code_gen"] if explicit else ["--instantiate", "used", "--no_code_gen"]


def probe(exe, extra, source, years):
    available = {}
    with TemporaryDirectory(prefix="cfcpp-edg-") as directory:
        path = Path(directory) / "probe.cpp"
        path.write_text(source + 'CFCPP_PROBE "__EDG_VERSION__" __EDG_VERSION__\n',
                        encoding="utf-8")
        for year in years:
            cmd = [*flags(exe, year, extra), "--preprocess", "--no_line_commands", path]
            p = subprocess.run(cmd, cwd=directory, capture_output=True, timeout=30)
            values = re.findall(rb'^CFCPP_PROBE "(\w+)"\s+(\d+)[Ll]?\s*$', p.stdout, re.MULTILINE)
            macros = {k.decode(): int(v) for k, v in values}
            require(not p.returncode and "__EDG_VERSION__" in macros and "__cplusplus" in macros,
                    f"EDG C++{year} probe failed (check EDG_BASE and driver flags) / " +
                    p.stderr[:800].decode("utf-8", "replace"))
            available[year] = macros
    return available


def error_number(stderr, path, line, status=2):
    pattern = DIRECTIVE if status == 4 else ERROR
    for file, number, code in pattern.findall(stderr):
        if file == bytes(path) and int(number) == line:
            return code.decode()
    return ""


def unavailable_header(stderr):
    match = NO_HEADER.search(stderr)
    if match:
        return match[1].decode("utf-8", "replace")
    return ""
