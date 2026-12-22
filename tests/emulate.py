"""Optional CPU-level verification. No OS calls, imported routines or dyld fixups."""
import struct
from unicorn import Uc, UC_ARCH_ARM64, UC_ARCH_X86, UC_MODE_ARM, UC_MODE_64
from unicorn.arm64_const import UC_ARM64_REG_SP, UC_ARM64_REG_LR, UC_ARM64_REG_X0, UC_ARM64_REG_PC
from unicorn.x86_const import UC_X86_REG_RSP, UC_X86_REG_RAX, UC_X86_REG_RIP


def execute(path, target):
    x64 = target.startswith("x86")
    u = Uc(UC_ARCH_X86, UC_MODE_64) if x64 else Uc(UC_ARCH_ARM64, UC_MODE_ARM)
    data = path.read_bytes()
    if target.endswith("windows"):
        header, = struct.unpack_from("<I", data, 60)
        count, = struct.unpack_from("<H", data, header + 6)
        optional_size, = struct.unpack_from("<H", data, header + 20)
        optional = header + 24
        start, = struct.unpack_from("<I", data, optional + 16)
        base, = struct.unpack_from("<Q", data, optional + 24)
        size, = struct.unpack_from("<I", data, optional + 56)
        u.mem_map(base, size)
        for i in range(count):
            _, addr, size, begin = struct.unpack_from("<4I", data, optional + optional_size + i * 40 + 8)
            if size:
                u.mem_write(base + addr, data[begin:begin+size])
    else:
        count, = struct.unpack_from("<I", data, 16)
        offset = 32
        for _ in range(count):
            kind, size = struct.unpack_from("<II", data, offset)
            if kind == 0x19:
                addr, n, f, length = struct.unpack_from("<4Q", data, offset + 24)
                if n and addr:
                    u.mem_map(addr, (n+4095) & -4096)
                    u.mem_write(addr, data[f:f+length])
                    if not f:
                        base = addr
            if kind == 0x80000028:
                start, = struct.unpack_from("<Q", data, offset + 8)
            offset += size

    top, end = 0x9000000, 0xa000000
    u.mem_map(top - 0x100000, 0x100000)
    u.mem_map(end, 0x1000)
    if x64:
        u.reg_write(UC_X86_REG_RSP, top - 40)
        u.mem_write(top - 40, struct.pack("<Q", end))
    else:
        u.reg_write(UC_ARM64_REG_SP, top)
        u.reg_write(UC_ARM64_REG_LR, end)
    u.emu_start(base + start, end, count=2_000_000)
    if u.reg_read(UC_X86_REG_RIP if x64 else UC_ARM64_REG_PC) != end:
        raise RuntimeError("emulation did not return")
    return u.reg_read(UC_X86_REG_RAX if x64 else UC_ARM64_REG_X0) & 0xffffffff


if __name__ == "__main__":
    import sys
    from pathlib import Path
    print(execute(Path(sys.argv[1]), sys.argv[2]))
