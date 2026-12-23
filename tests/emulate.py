"""CPU-level PE32+ and Mach-O checks with explicit, limited C import models."""
import json
import struct
from unicorn import Uc, UC_ARCH_ARM64, UC_ARCH_X86, UC_MODE_ARM, UC_MODE_64
from unicorn.arm64_const import UC_ARM64_REG_SP, UC_ARM64_REG_LR, UC_ARM64_REG_X0, UC_ARM64_REG_PC
from unicorn.x86_const import UC_X86_REG_RSP, UC_X86_REG_RAX, UC_X86_REG_RIP
from runtime_model import Runtime, read_string, GLOBALS


def load_pe(data, runtime):
    u = runtime.machine
    header, = struct.unpack_from("<I", data, 60)
    if data[header:header+4] != b"PE\0\0":
        raise ValueError("not a PE executable")
    machine, count = struct.unpack_from("<HH", data, header + 4)
    if machine != (0x8664 if runtime.x64 else 0xaa64):
        raise ValueError("unexpected machine type")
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
    rva, size = struct.unpack_from("<II", data, optional + 120)
    for offset in range(0, size, 20):
        lookup, _, _, library, iat = struct.unpack("<5I", u.mem_read(base + rva + offset, 20))
        if not library:
            break
        name = read_string(u, base + library)
        if name.lower() not in (b"ucrtbase.dll", b"kernel32.dll"):
            raise ValueError(f"unexpected DLL {name!r}")
        lookup = lookup or iat
        while True:
            entry, = struct.unpack("<Q", u.mem_read(base + lookup, 8))
            if not entry:
                break
            symbol = read_string(u, base + entry + 2).decode()
            u.mem_write(base + iat, struct.pack("<Q", runtime.symbol(symbol)))
            lookup += 8
            iat += 8
    return base + start


def load_macho(data, runtime):
    u = runtime.machine
    magic, arch = struct.unpack_from("<II", data, 0)
    if (magic, arch) != (0xfeedfacf, 0x100000c):
        raise ValueError("not an arm64 Mach-O")
    count, = struct.unpack_from("<I", data, 16)
    offset = 32
    base = start = symbols = strings = indirect = None
    pointers = []
    libraries = []
    for _ in range(count):
        kind, size = struct.unpack_from("<II", data, offset)
        if kind == 0x19:  # LC_SEGMENT_64, preferred base (no slide)
            addr, n, f, length = struct.unpack_from("<4Q", data, offset + 24)
            if n and addr:
                u.mem_map(addr, (n+4095) & -4096)
                u.mem_write(addr, data[f:f+length])
                if not f:
                    base = addr
            sections, = struct.unpack_from("<I", data, offset + 64)
            for index in range(sections):
                section = offset + 72 + 80 * index
                flags, reserved = struct.unpack_from("<II", data, section + 64)
                if (flags & 255) in (6, 7):  # non-lazy or lazy symbol pointers
                    address, length = struct.unpack_from("<QQ", data, section + 32)
                    pointers.append((address, length, reserved))
        if kind == 0x80000028:
            start, = struct.unpack_from("<Q", data, offset + 8)
        if kind == 2:
            symbols, _, strings = struct.unpack_from("<III", data, offset + 8)
        if kind == 0xb:
            indirect, = struct.unpack_from("<I", data, offset + 56)
        if kind == 0xc:
            name_offset, = struct.unpack_from("<I", data, offset + 8)
            libraries.append(data[offset + name_offset:offset + size].split(b"\0")[0])
        offset += size
    for address, length, reserved in pointers:
        for i in range(length // 8):
            index, = struct.unpack_from("<I", data, indirect + (reserved + i) * 4)
            if index & 0xc0000000:
                continue
            name_idx, kind, _, desc, value = struct.unpack_from("<IBBHQ", data, symbols + index*16)
            if kind & 14 == 0:  # N_UNDF
                ordinal = desc >> 8
                if not 0 < ordinal <= len(libraries) or libraries[ordinal-1] != b"/usr/lib/libSystem.B.dylib":
                    raise ValueError("unexpected external dylib")
                begin = strings + name_idx
                name = data[begin:data.index(0, begin)].decode()
                value = runtime.symbol(name.removeprefix("_"))
            u.mem_write(address + i*8, struct.pack("<Q", value))
    return base + start


def execute_report(path, target, stdin=b''):
    x64 = target.startswith("x86")
    u = Uc(UC_ARCH_X86, UC_MODE_64) if x64 else Uc(UC_ARCH_ARM64, UC_MODE_ARM)
    runtime = Runtime(u, x64, target.endswith("windows"))
    runtime.stdio.stdin.data.extend(stdin)
    loader = load_pe if target.endswith("windows") else load_macho
    start = loader(path.read_bytes(), runtime)
    top, end = 0x9000000, 0xa000000
    u.mem_map(top - 0x400000, 0x400000)
    u.mem_map(end, 0x1000)
    if x64:
        u.reg_write(UC_X86_REG_RSP, top - 40)
        u.mem_write(top - 40, struct.pack("<Q", end))
    else:
        u.reg_write(UC_ARM64_REG_SP, top)
        u.reg_write(UC_ARM64_REG_LR, end)
        if target.endswith("-darwin"):
            u.reg_write(UC_ARM64_REG_X0, 1)
            u.reg_write(UC_ARM64_REG_X0 + 1, GLOBALS + 32)
    u.emu_start(start, end, count=20_000_000)
    if runtime.status is None:
        if u.reg_read(UC_X86_REG_RIP if x64 else UC_ARM64_REG_PC) != end:
            raise RuntimeError("emulation did not return within the instruction limit")
        runtime.status = u.reg_read(UC_X86_REG_RAX if x64 else UC_ARM64_REG_X0) & 0xffffffff
    return {"result": runtime.status, "stdout": runtime.stdout.decode(),
            "stderr": runtime.stderr.decode(), "imports": sorted(set(runtime.functions.values()) | runtime.data_imports)}


def execute(path, target):
    return execute_report(path, target)["result"]


if __name__ == "__main__":
    import sys
    from pathlib import Path
    stdin = sys.stdin.buffer.read() if "--stdin" in sys.argv else b""
    result = execute_report(Path(sys.argv[1]), sys.argv[2], stdin)
    print(json.dumps(result) if "--json" in sys.argv else result["result"])
