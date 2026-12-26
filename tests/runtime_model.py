"""Small test model of selected C ABI calls. All addresses are guest addresses.

This deliberately runs neither a system loader nor any code from a target
SDK. Only calls through import tables parsed from the executable get here.
"""
import os
import struct
import time
from filesystem_model import Filesystem
from stdio_model import Stdio
from thread_model import Threads
from unicorn import UC_HOOK_CODE
from unicorn.arm64_const import UC_ARM64_REG_X0, UC_ARM64_REG_SP, UC_ARM64_REG_LR, UC_ARM64_REG_PC
from unicorn.x86_const import (UC_X86_REG_RAX, UC_X86_REG_RCX, UC_X86_REG_RDX,
                               UC_X86_REG_R8, UC_X86_REG_R9, UC_X86_REG_RSP, UC_X86_REG_RIP)

STUBS = 0xb000000
SIGNAL_RETURN = STUBS + 0xfff0
GLOBALS = 0xb010000
HEAP = 0x10000000


def read_string(machine, address, limit=1 << 20):
    out = bytearray()
    while len(out) < limit:
        n = min(limit - len(out), 4096 - (address & 4095))
        blob = machine.mem_read(address, n)
        end = blob.find(b"\0")
        if end >= 0:
            out.extend(blob[:end])
            return bytes(out)
        out.extend(blob)
        address += n
    raise ValueError("missing string terminator in guest")


class Runtime:
    def __init__(self, machine, x64, windows):
        self.machine = machine
        self.x64 = x64
        self.windows = windows
        self.rand_state = 1
        self.handlers = dict.fromkeys((2, 4, 8, 11, 15, 22 if windows else 6), 0)
        self.threads = Threads(self, GLOBALS)
        self.thread_callback = 0
        self.thread_template = b""
        self.zone_names = {}
        self.functions = {}
        self.stubs = {}
        self.data_imports = set()
        self.stdout = bytearray()
        self.stderr = bytearray()
        self.status = None
        self.termination = None
        self.exit_callbacks = {"exit": [], "quick_exit": []}
        self.exit_thread_callback = 0
        self.allocations = {}
        self.next = HEAP
        self.end = HEAP
        machine.mem_map(STUBS, 0x10000)
        machine.mem_write(SIGNAL_RETURN, b"\xc3" if x64 else b"\xc0\x03\x5f\xd6")
        machine.mem_map(GLOBALS, 0x1000)
        machine.mem_write(GLOBALS+8, struct.pack("<I", 1))
        machine.mem_write(GLOBALS+16, struct.pack("<Q", GLOBALS+32))
        machine.mem_write(GLOBALS+32, struct.pack("<QQ", GLOBALS+48, 0))
        machine.mem_write(GLOBALS+48, b"test\0")
        self.stdio = Stdio(self, GLOBALS, windows, read_string)
        self.fs = Filesystem(self)
        machine.hook_add(UC_HOOK_CODE, self.dispatch, begin=STUBS, end=STUBS + 0xffff)

    @property
    def thread_block(self):
        return self.threads.current.block

    @thread_block.setter
    def thread_block(self, address):
        self.threads.current.block = address

    @property
    def thread_finalizers(self):
        return self.threads.current.finalizers

    def symbol(self, name):
        if name in self.stdio.symbols:
            self.data_imports.add(name)
            return self.stdio.symbols[name]
        if name in self.stubs:
            return self.stubs[name]
        address = STUBS + 16 * len(self.functions)
        self.stubs[name] = address
        self.functions[address] = name
        self.machine.mem_write(address, b"\xc3" if self.x64 else b"\xc0\x03\x5f\xd6")
        return address

    def dispatch(self, machine, address, size, data):
        # emu_stop suspends before the stub's return instruction.
        current = self.threads.current
        if address == SIGNAL_RETURN:
            self.return_from_signal(current)
            return
        if current.resume == address:
            current.resume = 0
            return
        if self.x64:
            if machine.reg_read(UC_X86_REG_RSP) % 16 != 8:
                raise ValueError("misaligned x64 call")
            regs = [UC_X86_REG_RCX, UC_X86_REG_RDX, UC_X86_REG_R8, UC_X86_REG_R9]
        else:
            if machine.reg_read(UC_ARM64_REG_SP) % 16:
                raise ValueError("misaligned ARM64 call")
            regs = [UC_ARM64_REG_X0 + i for i in range(4)]
        args = [machine.reg_read(r) for r in regs]
        name = self.functions[address]
        if name in ("raise", "abort"):
            number = (22 if self.windows else 6) if name == "abort" else args[0] & 0xffffffff
            if self.deliver_signal(current, number, name == "abort"):
                return
            result = int(number not in self.handlers)
        else:
            result = self.call(name, *args)
        machine.reg_write(UC_X86_REG_RAX if self.x64 else UC_ARM64_REG_X0, result & ((1 << 64) - 1))

        if self.threads.pause:
            self.threads.pause = False
            current.resume = address
            machine.emu_stop()

    def deliver_signal(self, thread, number, aborting):
        # Redirect the guest call in place. Reuse the caller's shadow
        # space on Windows and keep the return address per guest thread.
        m = self.machine
        handler = self.handlers.get(number, 1)
        if handler == 1 and not aborting:
            return False
        if handler <= 1:
            self.status = 3 if self.windows else 128 + number
            m.emu_stop()
            return True
        if self.windows:
            self.handlers[number] = 0
        elif not aborting:
            for active in thread.signals:
                if active["number"] == number:
                    active["pending"] = True
                    return False
        if self.x64:
            sp = m.reg_read(UC_X86_REG_RSP)
            resume, = struct.unpack("<Q", m.mem_read(sp, 8))
            m.mem_write(sp, struct.pack("<Q", SIGNAL_RETURN))
            m.reg_write(UC_X86_REG_RCX, number)
            m.reg_write(UC_X86_REG_RIP, handler)
        else:
            resume = m.reg_read(UC_ARM64_REG_LR)
            m.reg_write(UC_ARM64_REG_LR, SIGNAL_RETURN)
            m.reg_write(UC_ARM64_REG_X0, number)
            m.reg_write(UC_ARM64_REG_PC, handler)
        thread.signals.append(dict(number=number, resume=resume, pending=False, aborting=aborting))
        return True

    def return_from_signal(self, thread):
        m = self.machine
        frame = thread.signals.pop()
        if frame["aborting"]:
            self.status = 3 if self.windows else 134
            m.emu_stop()
            return
        if not self.x64:
            m.reg_write(UC_ARM64_REG_LR, frame["resume"])
        # A masked Darwin signal becomes deliverable at this point.
        if frame["pending"] and self.deliver_signal(thread, frame["number"], False):
            return
        m.reg_write(UC_X86_REG_RAX if self.x64 else UC_ARM64_REG_X0, 0)
        m.reg_write(UC_X86_REG_RIP if self.x64 else UC_ARM64_REG_PC, frame["resume"])

    def argument(self, i):
        if self.x64:
            if i < 4:
                raise ValueError("expected argument in x64 stack area")
            return struct.unpack("<Q", self.machine.mem_read(
                self.machine.reg_read(UC_X86_REG_RSP) + (i + 1) * 8, 8))[0]
        return self.machine.reg_read(UC_ARM64_REG_X0 + i)

    def darwin_variadics(self):
        return self.machine.reg_read(UC_ARM64_REG_SP)

    def allocate(self, n):
        start = self.next
        self.next += ((n + 15) & -16) + 16
        if self.next - HEAP > (64 << 20):
            raise MemoryError("guest allocation limit")
        if self.next > self.end:
            end = (self.next + 4095) & -4096
            self.machine.mem_map(self.end, end - self.end)
            self.end = end
        self.allocations[start] = n
        return start

    def store_time(self, address, seconds):
        t = time.localtime(seconds)
        data = struct.pack("<9i", t.tm_sec, t.tm_min, t.tm_hour, t.tm_mday,
                           t.tm_mon - 1, t.tm_year - 1900, (t.tm_wday + 1) % 7,
                           t.tm_yday - 1, t.tm_isdst)
        if not self.windows:
            zone = t.tm_zone.encode() + b"\0"
            if zone not in self.zone_names:
                self.zone_names[zone] = self.allocate(len(zone))
                self.machine.mem_write(self.zone_names[zone], zone)
            data += struct.pack("<4xqQ", t.tm_gmtoff, self.zone_names[zone])
        self.machine.mem_write(address, data)

    def call(self, name, a, b, c, d):
        m = self.machine
        if name == "signal":
            number = a & 0xffffffff
            if number not in self.handlers:
                return -1
            previous = self.handlers[number]
            self.handlers[number] = b
            return previous
        fs_result = self.fs.call(name, a, b, c, d)
        if fs_result is not None:
            return fs_result
        thread_result = self.threads.call(name, a, b, c, d)
        if thread_result is not None:
            return thread_result
        if name == "_tlv_bootstrap" and not self.windows:
            key, offset = struct.unpack("<QQ", m.mem_read(a + 8, 16))
            if key != 1 or not self.thread_block or offset >= len(self.thread_template):
                raise ValueError("invalid TLV access")
            return self.thread_block + offset
        if name == "_tlv_atexit" and not self.windows:
            self.thread_finalizers.append((a, b))
            return 0
        if self.windows and name == "_register_thread_local_exe_atexit_callback":
            self.exit_thread_callback = a
            return 0
        if name in ("_crt_atexit", "_crt_at_quick_exit", "atexit", "at_quick_exit"):
            key = "quick_exit" if "quick" in name else "exit"
            self.exit_callbacks[key].append(a)
            return 0
        if name in ("exit", "_Exit", "quick_exit"):
            self.termination = name
            self.status = a & 0xffffffff
            m.emu_stop()
            return 0
        if name in ("__error", "_errno"):
            return self.threads.current.error
        if name == "__p___argc":
            return GLOBALS + 8
        if name == "__p___argv":
            return GLOBALS + 16
        if name in ("_configure_narrow_argv", "_initialize_narrow_environment"):
            return 0
        if name == "clock":
            return time.process_time_ns() // (1000000 if self.windows else 1000)
        if name == "getenv":
            # Exercise platform discovery with an empty guest environment.
            return 0
        if self.windows:
            if name == "GetDynamicTimeZoneInformation":
                key = "Pacific Standard Time".encode("utf-16-le")
                m.mem_write(a, bytes(432))
                m.mem_write(a + 172, key)
                return 1
            if name == "GetSystemTimePreciseAsFileTime":
                m.mem_write(a, struct.pack("<Q", (time.time_ns() + self.threads.offset) // 100 + 116444736000000000))
                return 0
            if name == "QueryPerformanceCounter":
                m.mem_write(a, struct.pack("<q", (time.monotonic_ns() + self.threads.offset) // 100))
                return 1
            if name == "QueryPerformanceFrequency":
                m.mem_write(a, struct.pack("<q", 10000000))
                return 1
        elif name in ("clock_gettime", "clock_getres"):
            if a not in (0, 6):
                return -1
            n = (time.monotonic_ns() if a else time.time_ns()) + self.threads.offset
            if name == "clock_getres":
                n = 1
            if b or name == "clock_gettime":
                m.mem_write(b, struct.pack("<qq", *divmod(n, 1000000000)))
            return 0
        if name == ("_localtime64_s" if self.windows else "localtime_r"):
            src, dst = (b, a) if self.windows else (a, b)
            seconds, = struct.unpack("<q", m.mem_read(src, 8))
            if self.windows and seconds < 0:
                return 22
            try:
                self.store_time(dst, seconds)
            except (OverflowError, OSError, ValueError):
                return 22 if self.windows else 0
            return 0 if self.windows else dst
        if name == ("_mktime64" if self.windows else "mktime"):
            sec, minute, hour, day, month, year, _, _, dst = struct.unpack(
                "<9i", m.mem_read(a, 36))
            try:
                seconds = int(time.mktime((year + 1900, month + 1, day,
                                           hour, minute, sec, 0, 0, dst)))
                if self.windows and seconds < 0:
                    return -1
                self.store_time(a, seconds)
                return seconds
            except (OverflowError, OSError, ValueError):
                return -1
        if self.windows and name in ("_get_timezone", "_get_dstbias"):
            value = time.timezone if name == "_get_timezone" else time.altzone - time.timezone
            m.mem_write(a, struct.pack("<i", value))
            return 0
        if self.windows and name == "_get_tzname":
            zone = time.tzname[d & 1].encode() + b"\0"
            m.mem_write(a, struct.pack("<Q", len(zone)))
            if len(zone) > c:
                return 34
            m.mem_write(b, zone)
            return 0
        if name == "rand_s" and self.windows:
            m.mem_write(a, os.urandom(4))
            return 0
        if name == "arc4random" and not self.windows:
            return int.from_bytes(os.urandom(4), "little")
        if name == "srand":
            self.rand_state = a & 0xffffffff
            return 0
        if name == "rand":
            if self.windows:
                self.rand_state = (214013 * self.rand_state + 2531011) & 0xffffffff
                return (self.rand_state >> 16) & 0x7fff
            self.rand_state = (1103515245 * self.rand_state + 12345) & 0xffffffff
            return self.rand_state >> 1
        if name == "malloc":
            return self.allocate(a)
        if name == "calloc":
            return self.allocate(a * b)
        if name == "free":
            if a:
                if a not in self.allocations:
                    raise ValueError("invalid guest free")
                self.allocations.pop(a)
            return 0
        if name == "realloc":
            dest = self.allocate(b)
            if a:
                count = min(self.allocations.pop(a), b)
                m.mem_write(dest, bytes(m.mem_read(a, count)))
            return dest
        if name == "strlen":
            return len(read_string(m, a))
        if name == "strerror":
            msg = f"Error {a & 0xffffffff}".encode() + bytes(1)
            m.mem_write(GLOBALS+256, msg)
            return GLOBALS+256
        if name == "strxfrm":
            text = read_string(m, b)
            if c:
                m.mem_write(a, (text + bytes(1))[:c])
            return len(text)
        if name == "strncmp":
            for i in range(min(c, 1 << 20)):
                x, y = m.mem_read(a+i, 1)[0], m.mem_read(b+i, 1)[0]
                if x != y or x == 0:
                    return x-y
            if c > (1 << 20):
                raise ValueError("string comparison limit")
            return 0
        if name in ("strcmp", "strcoll"):
            lhs, rhs = read_string(m, a), read_string(m, b)
            return (lhs > rhs) - (lhs < rhs)
        if name in ("memmove", "memcpy", "memset", "memcmp"):
            if c > 64 << 20:
                raise MemoryError("guest block limit")
            if name == "memcmp":
                lhs, rhs = m.mem_read(a, c), m.mem_read(b, c)
                return (lhs > rhs) - (lhs < rhs)
            m.mem_write(a, bytes([b & 255]) * c if name == "memset" else bytes(m.mem_read(b, c)))
            return a
        return self.stdio.call(name, a, b, c, d)
