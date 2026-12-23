"""Thread imports and runnable guest contexts for the PE and Mach-O tests."""
from dataclasses import dataclass, field
import struct


@dataclass
class Thread:
    number: int
    entry: int
    arg: int
    error: int
    top: int = 0
    context: object = None
    block: int = 0
    finalizers: list = field(default_factory=list)
    exiting: bool = False
    finished: bool = False
    closed: bool = False
    waiting: int = 0
    wake: int = 0
    resume: int = 0


class Threads:
    def __init__(self, runtime, error):
        self.runtime = runtime
        self.current = Thread(1, 0, 0, error)
        self.all = {1: self.current}
        self.offset = 0
        self.pause = False

    def sleep(self, ns):
        if len(self.all) == 1:
            self.offset += ns
        else:
            self.current.wake = self.offset + ns
            self.pause = True

    def next(self):
        active = [t for t in self.all.values()
                  if not t.finished and not (t.waiting and not self.all[t.waiting].finished)]
        if not active:
            raise RuntimeError("all guest threads are blocked")
        wakes = [t.wake for t in active if t.wake > self.offset]
        if wakes:
            tick = min(wakes) if len(active) == len(wakes) else self.offset + 100000
            self.offset = min(tick, min(wakes))
        runnable = [t for t in active if t.wake <= self.offset]
        return next((t for t in runnable if t.number > self.current.number), runnable[0])

    def call(self, name, a, b, c, d):
        r = self.runtime
        m = r.machine
        if name in ("pthread_create", "_beginthreadex"):
            if b or (r.windows and (a or r.argument(4) & 0xffffffff)):
                raise ValueError("unsupported thread creation options")
            if len(self.all) >= 64:
                return 0 if r.windows else 35
            number = len(self.all) + 1
            self.all[number] = Thread(number, c, d, r.allocate(4))
            if r.windows:
                if addr := r.argument(5):
                    m.mem_write(addr, struct.pack("<I", number))
                return 0x10000 + number
            m.mem_write(a, struct.pack("<Q", number))
            return 0
        if name in ("pthread_self", "GetCurrentThreadId"):
            return self.current.number
        if name in ("WaitForSingleObject", "CloseHandle", "pthread_join", "pthread_detach"):
            target = self.all.get(a - 0x10000 if r.windows else a)
            if not target or target.closed:
                raise ValueError("invalid thread handle")
            if name == "WaitForSingleObject" and b & 0xffffffff != 0xffffffff:
                raise ValueError("expected untimed join")
            if name == "pthread_join" and b:
                raise ValueError("expected discarded thread result")
            if name in ("pthread_join", "WaitForSingleObject") and not target.finished:
                self.current.waiting = target.number
                self.pause = True
            target.closed = name != "WaitForSingleObject"
            return int(name == "CloseHandle")
        if name == "sched_yield":
            self.sleep(0)
            return 0
        if name == "Sleep":
            self.sleep((a & 0xffffffff) * 1000000)
            return 0
        if name == "nanosleep":
            seconds, ns = struct.unpack("<qq", m.mem_read(a, 16))
            if seconds < 0 or not 0 <= ns < 1000000000:
                raise ValueError("invalid timespec")
            self.sleep(seconds * 1000000000 + ns)
            return 0
        if name == "GetActiveProcessorCount":
            if a & 0xffff != 0xffff:
                raise ValueError("expected all processor groups")
            return 1
        if name == "sysctlbyname":
            if (bytes(m.mem_read(a, 14)) != b"hw.logicalcpu\0" or
                    struct.unpack("<Q", m.mem_read(c, 8))[0] != 4):
                raise ValueError("unsupported sysctl request")
            m.mem_write(b, struct.pack("<I", 1))
            return 0
