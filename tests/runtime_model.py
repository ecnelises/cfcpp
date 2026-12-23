"""Small test model of selected C ABI calls. All addresses are guest addresses.

This deliberately runs neither a system loader nor any code from a target
SDK. Only calls through import tables parsed from the executable get here.
"""
import os
import struct
from stdio_model import Stdio
from unicorn import UC_HOOK_CODE
from unicorn.arm64_const import UC_ARM64_REG_X0, UC_ARM64_REG_SP
from unicorn.x86_const import (UC_X86_REG_RAX, UC_X86_REG_RCX, UC_X86_REG_RDX,
                               UC_X86_REG_R8, UC_X86_REG_R9, UC_X86_REG_RSP)

STUBS = 0xb000000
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
        self.functions = {}
        self.data_imports = set()
        self.stdout = bytearray()
        self.stderr = bytearray()
        self.status = None
        self.allocations = {}
        self.next = HEAP
        self.end = HEAP
        machine.mem_map(STUBS, 0x10000)
        machine.mem_map(GLOBALS, 0x1000)
        machine.mem_write(GLOBALS+8, struct.pack("<I", 1))
        machine.mem_write(GLOBALS+16, struct.pack("<Q", GLOBALS+32))
        machine.mem_write(GLOBALS+32, struct.pack("<QQ", GLOBALS+48, 0))
        machine.mem_write(GLOBALS+48, b"test\0")
        self.stdio = Stdio(self, GLOBALS, windows, read_string)
        machine.hook_add(UC_HOOK_CODE, self.dispatch, begin=STUBS, end=STUBS + 0xffff)

    def symbol(self, name):
        if name in self.stdio.symbols:
            self.data_imports.add(name)
            return self.stdio.symbols[name]
        address = STUBS + 16 * len(self.functions)
        self.functions[address] = name
        self.machine.mem_write(address, b"\xc3" if self.x64 else b"\xc0\x03\x5f\xd6")
        return address

    def dispatch(self, machine, address, size, data):
        if self.x64:
            if machine.reg_read(UC_X86_REG_RSP) % 16 != 8:
                raise ValueError("misaligned x64 call")
            regs = [UC_X86_REG_RCX, UC_X86_REG_RDX, UC_X86_REG_R8, UC_X86_REG_R9]
        else:
            if machine.reg_read(UC_ARM64_REG_SP) % 16:
                raise ValueError("misaligned ARM64 call")
            regs = [UC_ARM64_REG_X0 + i for i in range(4)]
        args = [machine.reg_read(r) for r in regs]
        result = self.call(self.functions[address], *args)
        machine.reg_write(UC_X86_REG_RAX if self.x64 else UC_ARM64_REG_X0, result & ((1 << 64) - 1))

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

    def call(self, name, a, b, c, d):
        m = self.machine
        if name in ("exit", "_Exit", "quick_exit"):
            self.status = a & 0xffffffff
            m.emu_stop()
            return 0
        if name in ("__error", "_errno"):
            return GLOBALS
        if name == "__p___argc":
            return GLOBALS + 8
        if name == "__p___argv":
            return GLOBALS + 16
        if name in ("_configure_narrow_argv", "_initialize_narrow_environment"):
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
