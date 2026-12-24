"""Run one local, checked cfcpp request in a fresh macOS sandbox."""
from pathlib import Path
import resource
import subprocess
import sys
import tempfile

COMPILER = Path(__file__).resolve().parents[1] / "build/bin/cfcpp"
POLICY = """(version 1)
(deny default)
(import "dyld-support.sb")
(allow process-exec (literal (param "ENGINE")))
(allow file-read* file-map-executable
  (literal (param "ENGINE")) (subpath "/System/Library") (subpath "/usr/lib"))
(allow sysctl-read)
"""


def limits():
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    resource.setrlimit(resource.RLIMIT_CPU, (25, 25))
    resource.setrlimit(resource.RLIMIT_FSIZE, (0, 0))


def run(data, compiler=COMPILER, timeout=30):
    if len(data) > 8 << 20:
        raise ValueError("request exceeds 8 MiB")
    engine = str(compiler.resolve(strict=True))
    # Only the local launcher chooses the binary. A request cannot add flags.
    command = ["/usr/bin/sandbox-exec", "-D", "ENGINE=" + engine, "-p", POLICY, engine, "--request"]
    with tempfile.TemporaryDirectory(prefix="cfcpp-job-") as workspace:
        job = subprocess.run(command, input=data, capture_output=True, env={"TZ": "UTC", "LC_ALL": "C"},
                             timeout=timeout, cwd=workspace, preexec_fn=limits)
    if job.returncode:
        raise RuntimeError(f"checked worker exited {job.returncode}: {job.stderr[:250]!r}")
    if len(job.stdout) > (16 << 20) + 1:
        raise ValueError("result exceeds 16 MiB")
    return job.stdout


if __name__ == "__main__":
    try:
        sys.stdout.buffer.write(run(sys.stdin.buffer.read((8 << 20) + 1)))
    except (ValueError, RuntimeError, subprocess.TimeoutExpired, OSError) as error:
        sys.exit(str(error))
