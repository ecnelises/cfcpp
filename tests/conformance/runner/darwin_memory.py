"""Sample a private compiler process group on Darwin."""
import ctypes as c
import errno
import os


# RUSAGE_INFO_V0 from <sys/resource.h>. The footprint includes memory the
# kernel has compressed, which can disappear from the resident byte count.
class Usage(c.Structure):
    _fields_ = [("uuid", c.c_uint8 * 16), ("counters", c.c_uint64 * 6),
                ("resident", c.c_uint64), ("footprint", c.c_uint64),
                ("times", c.c_uint64 * 2)]


libproc = c.CDLL("/usr/lib/libproc.dylib", use_errno=True)
libproc.proc_listpgrppids.argtypes = [c.c_int, c.c_void_p, c.c_int]
libproc.proc_pid_rusage.argtypes = [c.c_int, c.c_int, c.c_void_p]


def group_memory(pgid):
    """Count the driver, frontends and linker against a single budget."""
    members = (c.c_int * 16)()
    while True:
        count = libproc.proc_listpgrppids(pgid, members, c.sizeof(members))
        if count < 0:
            err = c.get_errno()
            if err in (errno.ESRCH, errno.ENOENT):
                return None
            raise OSError(err, "cannot list compiler processes: " + os.strerror(err))
        if count < len(members):
            break
        members = (c.c_int * (len(members) * 2))()

    if not count:
        return None
    total = 0
    usage = Usage()
    for pid in members[:count]:
        if libproc.proc_pid_rusage(pid, 0, c.byref(usage)):
            err = c.get_errno()
            if err in (errno.ESRCH, errno.ENOENT):
                continue  # The process exited after enumeration.
            raise OSError(err, "cannot read compiler memory: " + os.strerror(err))
        total += max(usage.resident, usage.footprint)
    return total
