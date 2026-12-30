"""Run compiler probes in private, resource-bounded process groups."""
import os
import signal
import subprocess
import sys
from tempfile import TemporaryFile
import time

if os.name == "posix":
    import resource

if sys.platform == "darwin":
    from .darwin_memory import group_memory
if os.name == "nt":
    from . import windows_job

REFERENCE_MIB = 512
MEMORY_LIMIT = ("windows-job-commit" if os.name == "nt" else
                "sampled-group-memory" if sys.platform == "darwin" else "rlimit-as")


class MemoryLimit(OSError):
    pass


def limit_resources(memory_mib, file_mib):
    limits = [(resource.RLIMIT_FSIZE, file_mib * 1024**2), (resource.RLIMIT_CORE, 0)]
    # Darwin aliases RLIMIT_AS to RLIMIT_RSS. Monitor the whole group instead.
    if sys.platform != "darwin":
        limits.append((resource.RLIMIT_AS, memory_mib * 1024**2))
    for kind, maximum in limits:
        soft, _ = resource.getrlimit(kind)
        if soft != resource.RLIM_INFINITY:
            maximum = min(soft, maximum)
        resource.setrlimit(kind, (maximum, maximum))


def terminate(signum, frame):
    # Let the process-group cleanup run when a terminal or job runner stops us.
    raise SystemExit(128 + signum)


def wait(process, timeout, memory_mib):
    if sys.platform != "darwin":
        process.wait(timeout=timeout)
        return
    deadline = time.monotonic() + timeout
    while process.poll() is None:
        used = group_memory(process.pid)
        if used is None:
            if process.poll() is not None:
                return
            raise OSError("cannot monitor compiler process group")
        if used > memory_mib * 1024**2:
            raise MemoryLimit(f"compiler group resident memory limit exceeded ({memory_mib} MiB)")
        left = deadline - time.monotonic()
        if left <= 0:
            raise subprocess.TimeoutExpired(process.args, timeout)
        try:
            process.wait(timeout=min(0.02, left))
        except subprocess.TimeoutExpired:
            pass


def capture(command, cwd=None, timeout=20, data=None, *, memory_mib=REFERENCE_MIB,
            file_mib=64, output_bytes=4 * 1024**2, env=None, merge_stderr=False):
    # Temporary files keep compiler diagnostics out of the runner's heap while
    # waiting and let us supervise grandchildren without blocking on pipes.
    if os.name not in ("posix", "nt"):
        raise OSError("compiler probes require process groups or Windows jobs")
    if min(memory_mib, file_mib, timeout) <= 0 or output_bytes < 0:
        raise ValueError("expected positive resource limits")
    with TemporaryFile() as inp, TemporaryFile() as out, TemporaryFile() as err:
        if data is not None:
            inp.write(data)
            inp.seek(0)
        # Redirect before the child starts. A later concatenation loses
        # the ordering required by text diagnostics checked with 2>&1.
        diagnostic = out if merge_stderr else err
        if os.name == "nt":
            status = windows_job.run(command, cwd, timeout, (inp, out, diagnostic),
                                     memory_mib, file_mib, env)
            out.seek(0)
            err.seek(0)
            return subprocess.CompletedProcess(command, status,
                                               out.read(output_bytes), err.read(output_bytes))
        with subprocess.Popen(command, cwd=cwd, stdin=inp if data is not None else subprocess.DEVNULL,
                              stdout=out, stderr=diagnostic, start_new_session=True,
                              env=env,
                              preexec_fn=lambda: limit_resources(memory_mib, file_mib)) as process:
            handle_term = signal.getsignal(signal.SIGTERM) == signal.SIG_DFL
            try:
                if handle_term:
                    signal.signal(signal.SIGTERM, terminate)
                wait(process, timeout, memory_mib)
            finally:
                # A driver may exit before its frontend, even on failure.
                try:
                    os.killpg(process.pid, signal.SIGKILL)
                except ProcessLookupError:
                    pass
                process.wait()
                if handle_term:
                    signal.signal(signal.SIGTERM, signal.SIG_DFL)
        out.seek(0)
        err.seek(0)
        return subprocess.CompletedProcess(command, process.returncode,
                                           out.read(output_bytes), err.read(output_bytes))
