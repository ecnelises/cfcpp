"""CPU-level PE32+ and Mach-O checks with explicit, limited C import models."""
import gc
import json
import struct
from unicorn import Uc, UC_ARCH_ARM64, UC_ARCH_X86, UC_MODE_ARM, UC_MODE_64
from unicorn.arm64_const import UC_ARM64_REG_SP, UC_ARM64_REG_LR, UC_ARM64_REG_X0, UC_ARM64_REG_PC, UC_ARM64_REG_X18
from unicorn.x86_const import UC_X86_REG_RSP, UC_X86_REG_RAX, UC_X86_REG_RIP, UC_X86_REG_GS_BASE, UC_X86_REG_RCX, UC_X86_REG_RDX, UC_X86_REG_R8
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
        if name.lower() not in (b"ucrtbase.dll", b"kernel32.dll",
                                b"api-ms-win-core-synch-l1-2-0.dll"):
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
    tls, size = struct.unpack_from("<II", data, optional + 112 + 8 * 9)
    if tls:
        if size < 40:
            raise ValueError("truncated PE TLS directory")
        first, last, index, callbacks, extra, flags = struct.unpack(
            "<QQQQII", u.mem_read(base + tls, 40))
        if not 0 < last - first <= (64 << 20) or extra > (64 << 20):
            raise ValueError("invalid PE TLS template")
        # A nonzero slot also checks that the generated code reads _tls_index.
        runtime.thread_template = bytes(u.mem_read(first, last - first)) + bytes(extra)
        u.mem_write(index, struct.pack("<I", 1))
        if callbacks:
            runtime.thread_callback, = struct.unpack("<Q", u.mem_read(callbacks, 8))
        activate_thread(runtime)
    return base + start


def activate_thread(runtime):
    u = runtime.machine
    block = runtime.allocate(len(runtime.thread_template))
    u.mem_write(block, runtime.thread_template)
    if runtime.windows:
        slots = runtime.allocate(16)
        teb = runtime.allocate(0x60)
        u.mem_write(slots, struct.pack("<QQ", 0, block))
        u.mem_write(teb + 0x58, struct.pack("<Q", slots))
        u.reg_write(UC_X86_REG_GS_BASE if runtime.x64 else UC_ARM64_REG_X18, teb)
    else:
        runtime.thread_block = block
    return block


def macho_import(runtime, libraries, ordinal, name):
    if not 0 < ordinal <= len(libraries) or libraries[ordinal-1] != b"/usr/lib/libSystem.B.dylib":
        raise ValueError("unexpected external dylib")
    return runtime.symbol(name.removeprefix("_"))


def bind_macho(program, runtime, segments, libraries):
    # LC_DYLD_INFO pointer binds also cover addresses embedded in ordinary
    # globals. These locations have no entry in the indirect symbol table.
    pos = ordinal = addend = offset = 0
    name = None
    base = size = 0

    def integer(signed=False):
        nonlocal pos
        value = 0
        for shift in range(0, 64, 7):
            if pos == len(program):
                break
            byte = program[pos]
            pos += 1
            value |= (byte & 127) << shift
            if byte < 128:
                if signed and byte & 64:
                    value -= 1 << (shift + 7)
                return value
        raise ValueError("invalid Mach-O bind integer")

    while pos < len(program):
        op, arg = divmod(program[pos], 16)
        pos += 1
        if op == 0:
            break
        if op in (1, 2):
            ordinal = arg if op == 1 else integer()
        elif op == 4:
            end = program.index(0, pos)
            name = program[pos:end].decode()
            pos = end + 1
        elif op == 5:
            if arg != 1:
                raise ValueError("expected Mach-O pointer bind")
        elif op == 6:
            addend = integer(signed=True)
        elif op == 7:
            if arg >= len(segments):
                raise ValueError("missing Mach-O bind segment")
            base, size = segments[arg]
            offset = integer()
        elif op == 8:
            # LLD uses a wrapping unsigned delta to move backwards.
            offset = (offset + integer()) & 0xffffffffffffffff
        elif 9 <= op <= 12:
            count = integer() if op == 12 else 1
            skip = integer() if op in (10, 12) else arg * 8 if op == 11 else 0
            if not base or not name or offset + (count-1) * (8+skip) + 8 > size:
                raise ValueError("invalid Mach-O bind location")
            value = macho_import(runtime, libraries, ordinal, name) + addend
            for _ in range(count):
                runtime.machine.mem_write(base + offset, struct.pack("<Q", value))
                offset = (offset + 8 + skip) & 0xffffffffffffffff
        else:
            raise ValueError("unsupported Mach-O bind opcode")


def load_macho(data, runtime):
    u = runtime.machine
    magic, arch = struct.unpack_from("<II", data, 0)
    if (magic, arch) != (0xfeedfacf, 0x100000c):
        raise ValueError("not an arm64 Mach-O")
    count, = struct.unpack_from("<I", data, 16)
    offset = 32
    base = start = symbols = strings = indirect = None
    pointers = []
    segments = []
    bindings = b""
    descriptors = []
    template = None
    libraries = []
    for _ in range(count):
        kind, size = struct.unpack_from("<II", data, offset)
        if kind == 0x19:  # LC_SEGMENT_64, preferred base (no slide)
            addr, n, f, length = struct.unpack_from("<4Q", data, offset + 24)
            segments.append((addr, n))
            if n and addr:
                u.mem_map(addr, (n+4095) & -4096)
                u.mem_write(addr, data[f:f+length])
                if not f:
                    base = addr
            sections, = struct.unpack_from("<I", data, offset + 64)
            for index in range(sections):
                section = offset + 72 + 80 * index
                flags, reserved = struct.unpack_from("<II", data, section + 64)
                address, length = struct.unpack_from("<QQ", data, section + 32)
                if (flags & 255) == 0x11:  # S_THREAD_LOCAL_REGULAR
                    template = address, length
                if (flags & 255) == 0x13:  # S_THREAD_LOCAL_VARIABLES
                    if length % 24:
                        raise ValueError("truncated TLV descriptor")
                    descriptors.extend(range(address, address + length, 24))
                if (flags & 255) in (6, 7, 0x14):  # non-lazy, lazy or TLV pointers
                    pointers.append((address, length, reserved))
        if kind == 0x80000028:
            start, = struct.unpack_from("<Q", data, offset + 8)
        if kind in (0x22, 0x80000022):
            begin, length = struct.unpack_from("<II", data, offset + 16)
            bindings = data[begin:begin+length]
        if kind == 2:
            symbols, _, strings = struct.unpack_from("<III", data, offset + 8)
        if kind == 0xb:
            indirect, = struct.unpack_from("<I", data, offset + 56)
        if kind == 0xc:
            name_offset, = struct.unpack_from("<I", data, offset + 8)
            libraries.append(data[offset + name_offset:offset + size].split(b"\0")[0])
        offset += size
    bind_macho(bindings, runtime, segments, libraries)
    for address, length, reserved in pointers:
        for i in range(length // 8):
            index, = struct.unpack_from("<I", data, indirect + (reserved + i) * 4)
            if index & 0xc0000000:
                continue
            name_idx, kind, _, desc, value = struct.unpack_from("<IBBHQ", data, symbols + index*16)
            if kind & 14 == 0:  # N_UNDF
                begin = strings + name_idx
                name = data[begin:data.index(0, begin)].decode()
                value = macho_import(runtime, libraries, desc >> 8, name)
            u.mem_write(address + i*8, struct.pack("<Q", value))
    if descriptors:
        if not template or not 0 < template[1] <= (64 << 20):
            raise ValueError("missing Mach-O thread data")
        runtime.thread_template = bytes(u.mem_read(*template))
        thunk = runtime.symbol("_tlv_bootstrap")
        for desc in descriptors:
            offset, = struct.unpack("<Q", u.mem_read(desc + 16, 8))
            if offset >= len(runtime.thread_template):
                raise ValueError("invalid TLV descriptor offset")
            u.mem_write(desc, struct.pack("<QQ", thunk, 1))
        activate_thread(runtime)
    return base + start


TOP, END = 0x9000000, 0xa000000


def load_program(path, target, stdin=b''):
    # Unicorn's callbacks and the guest runtime refer back to the engine.
    # Its native translator buffer can reserve a GiB without contributing
    # to Python's collection thresholds. Reclaim previous guests first.
    gc.collect()
    x64 = target.startswith("x86")
    u = Uc(UC_ARCH_X86, UC_MODE_64) if x64 else Uc(UC_ARCH_ARM64, UC_MODE_ARM)
    runtime = Runtime(u, x64, "-windows" in target)
    runtime.stdio.stdin.data.extend(stdin)
    loader = load_pe if runtime.windows else load_macho
    start = loader(path.read_bytes(), runtime)
    u.mem_map(TOP - 0x400000, 0x400000)
    u.mem_map(END, 0x1000)
    return runtime, start


def prepare_call(runtime, top, args):
    u, x64 = runtime.machine, runtime.x64
    if x64:
        u.reg_write(UC_X86_REG_RSP, top - 40)
        u.mem_write(top - 40, struct.pack("<Q", END))
        regs = [UC_X86_REG_RCX, UC_X86_REG_RDX, UC_X86_REG_R8]
    else:
        u.reg_write(UC_ARM64_REG_SP, top)
        u.reg_write(UC_ARM64_REG_LR, END)
        regs = [UC_ARM64_REG_X0 + i for i in range(3)]
    for reg, value in zip(regs, args):
        u.reg_write(reg, value)


def invoke(runtime, start, *args):
    u, x64 = runtime.machine, runtime.x64
    pc = UC_X86_REG_RIP if x64 else UC_ARM64_REG_PC
    prepare_call(runtime, TOP, args)
    threads = runtime.threads
    threads.current.top = TOP
    budget = 20_000_000
    threaded = any(f in ("pthread_create", "_beginthreadex")
                   for f in runtime.functions.values())
    while budget:
        quantum = min(budget, 4096) if threaded else budget
        budget -= quantum
        u.emu_start(start, END, count=quantum)
        if runtime.status is not None:
            return runtime.status
        t = threads.current
        start = u.reg_read(pc)
        if start == END:
            if t.number == 1:
                break
            if runtime.thread_callback and not t.exiting:
                t.exiting = True
                prepare_call(runtime, t.top, (0, 3, 0))
                start = runtime.thread_callback
                continue
            if t.finalizers:
                start, context = t.finalizers.pop()
                prepare_call(runtime, t.top, (context,))
                continue
            t.finished = True
        other = threads.next()
        other.waiting = other.address = 0
        if other is t:
            continue
        if not t.finished:
            t.context = u.context_save()
        threads.current = other
        if other.context is None:
            other.top = runtime.allocate(1 << 20) + (1 << 20)
            if runtime.thread_template:
                activate_thread(runtime)
            prepare_call(runtime, other.top, (other.arg,))
            start = other.entry
        else:
            u.context_restore(other.context)
            start = u.reg_read(pc)
    else:
        raise RuntimeError("emulation did not return within the instruction limit")
    return u.reg_read(UC_X86_REG_RAX if x64 else UC_ARM64_REG_X0) & 0xffffffff


def execute_report(path, target, stdin=b''):
    runtime, start = load_program(path, target, stdin)
    args = () if runtime.windows else (1, GLOBALS + 32)
    status = invoke(runtime, start, *args)
    if not runtime.windows and runtime.status is None:
        runtime.termination = "exit"
    if runtime.termination in runtime.exit_callbacks:
        callbacks = runtime.exit_callbacks[runtime.termination]
        runtime.status = None
        if runtime.termination == "exit":
            if runtime.exit_thread_callback:
                invoke(runtime, runtime.exit_thread_callback, 0, 0, 0)
            # Calling exit bypasses the wrapper around main. Darwin's
            # initial thread still runs its TLV destructors before atexit.
            while runtime.thread_finalizers and runtime.status is None:
                callback, context = runtime.thread_finalizers.pop()
                invoke(runtime, callback, context)
        while callbacks and runtime.status is None:
            invoke(runtime, callbacks.pop())
        if runtime.status is not None:
            status = runtime.status
    elif runtime.status is None and runtime.thread_callback:
        # Returning from a freestanding PE entry detaches the initial thread.
        invoke(runtime, runtime.thread_callback, 0, 0, 0)
    return {"result": status, "stdout": runtime.stdout.decode(),
            "stderr": runtime.stderr.decode(), "imports": sorted(set(runtime.functions.values()) | runtime.data_imports)}


def execute(path, target):
    return execute_report(path, target)["result"]


if __name__ == "__main__":
    import sys
    from pathlib import Path
    stdin = sys.stdin.buffer.read() if "--stdin" in sys.argv else b""
    result = execute_report(Path(sys.argv[1]), sys.argv[2], stdin)
    print(json.dumps(result) if "--json" in sys.argv else result["result"])
