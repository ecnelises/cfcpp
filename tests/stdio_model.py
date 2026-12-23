"""C file and format imports for the Darwin and UCRT ABI tests only.

This module works on bytes in the emulated address space. No guest path or
format is passed to libc. Model only the conversions checked in the tests.
"""
import re
import struct

MAX = 1 << 20
PRINT = re.compile(rb"%([-+0 #]*)(\d+|\*)?(?:\.(\d*|\*))?(hh|ll|[hljztL])?([diuoxXscfFeEgGn])")
SCAN = re.compile(rb"%(\*)?(\d+)?(hh|ll|[hljztL])?(\[\^?\]?[^\]]*\]|[csdiuoxXfFeEgGaAn])")
INTEGER = {b"d": rb"[+-]?[0-9]+", b"u": rb"[+-]?[0-9]+", b"o": rb"[+-]?[0-7]+",
           b"x": rb"[+-]?(?:0[xX])?[0-9a-fA-F]+",
           b"i": rb"[+-]?(?:0[xX][0-9a-fA-F]+|0[0-7]*|[1-9][0-9]*)"}
FLOAT = rb"[+-]?(?:0[xX][a-fA-F0-9.]+(?:[pP][+-]?\d+)?|(?:\d+\.?\d*|\.\d+)(?:[Ee][+-]?\d+)?)"


def integer(n, width, signed=False):
    mask = 1 << (8 * width)
    n %= mask
    return n - mask if signed and n >= mask // 2 else n


def limited(n):
    if not 0 <= n <= MAX:
        raise ValueError("I/O model size limit")
    return n


class File:
    def __init__(self, data, append=False):
        self.data = data
        self.position = 0
        self.append = append
        self.eof = False
        self.pushed = None

    def seek(self, position):
        self.position = limited(position)
        self.eof = False
        self.pushed = None

    def write(self, data):
        if self.append:
            self.position = len(self.data)
        end = limited(self.position + len(data))
        if end > len(self.data):
            self.data.extend(bytes(end - len(self.data)))
        self.data[self.position:end] = data
        self.position = end

    def unread(self):
        if self.pushed is None:
            return bytes(self.data[self.position:])
        return bytes([self.pushed]) + bytes(self.data[self.position:])

    def tell(self):
        return self.position - int(self.pushed is not None and self.position > 0)

    def read(self, count):
        limited(count)
        if not count:
            return b""
        data = self.unread()[:count]
        self.position += len(data) - int(self.pushed is not None)
        self.pushed = None
        if len(data) < count:
            self.eof = True
        return data

    def get(self):
        data = self.read(1)
        return data[0] if data else -1


class Stdio:
    def __init__(self, runtime, base, windows, read_string):
        self.rt = runtime
        self.machine = runtime.machine
        self.string = lambda p: read_string(self.machine, p)
        self.windows = windows
        self.symbols = {}
        self.handles = []
        self.files = {}
        self.paths = {}
        self.descriptors = {}
        for i, data in enumerate((bytearray(), runtime.stdout, runtime.stderr)):
            handle, slot = base + 96 + 8*i, base + 128 + 8*i
            self.machine.mem_write(slot, struct.pack("<Q", handle))
            self.symbols[("__stdinp", "__stdoutp", "__stderrp")[i]] = slot
            self.handles.append(handle)
            self.files[handle] = File(data)
        self.stdin, self.stdout, self.stderr = [self.files[p] for p in self.handles]

    def size(self, length):
        return {b"hh": 1, b"h": 2, b"l": 4 if self.windows else 8,
                b"ll": 8, b"z": 8, b"t": 8, b"j": 8, None: 4}[length]

    def arguments(self, ap):
        def pop():
            nonlocal ap
            number, = struct.unpack("<Q", self.machine.mem_read(ap, 8))
            ap += 8
            return number
        return pop

    def format_args(self, name, a, b, c, d):
        # Decode UCRT's option word, count, optional locale, and va_list.
        # Darwin passes unnamed arguments in aligned stack slots.
        if name == "__stdio_common_vfprintf":
            return "fprintf", b, 0, self.string(c), self.arguments(self.rt.argument(4))
        if name == "__stdio_common_vfscanf":
            return "fscanf", b, 0, self.string(c), self.arguments(self.rt.argument(4))
        if name == "__stdio_common_vsprintf":
            return "snprintf", b, c, self.string(d), self.arguments(self.rt.argument(5))
        if name == "__stdio_common_vsscanf":
            return "sscanf", b, c, self.string(d), self.arguments(self.rt.argument(5))
        key = name.removeprefix("v")
        if key in ("printf", "scanf"):
            dest, count, fmt, ap = 0, 0, a, b
        elif key in ("fprintf", "fscanf", "sscanf", "sprintf"):
            dest, count, fmt, ap = a, (1 << 64)-1, b, c
        elif key == "snprintf":
            dest, count, fmt, ap = a, b, c, d
        else:
            raise NotImplementedError("unmodeled formatted import " + name)
        if not name.startswith("v"):
            ap = self.rt.darwin_variadics()
        return key, dest, count, self.string(fmt), self.arguments(ap)

    def display(self, name, dest, count, fmt, pop):
        out = bytearray()
        i = 0
        while i < len(fmt):
            if fmt[i] != 37:
                out.append(fmt[i])
                i += 1
                continue
            if fmt[i:i+2] == b"%%":
                out.append(37)
                i += 2
                continue
            match = PRINT.match(fmt, i)
            if not match:
                raise NotImplementedError("unmodeled output conversion")
            flags, width, precision, length, conv = match.groups()
            i = match.end()
            w = integer(pop(), 4, True) if width == b"*" else int(width or 0)
            if w < 0:
                flags += b"-"
                w = -w
            p = (integer(pop(), 4, True) if precision == b"*" else
                 -1 if precision is None else int(precision or 0))
            spec = b"%" + flags + str(limited(w)).encode()
            if p >= 0:
                spec += b"." + str(limited(p)).encode()
            n = pop()
            if conv == b"n":
                self.store(n, len(out), self.size(length))
                continue
            if conv == b"s":
                arg = self.string(n)
            elif conv == b"c":
                arg = n & 255
            elif conv in b"fFeEgG":
                arg, = struct.unpack("<d", struct.pack("<Q", n))
            else:
                arg = integer(n, self.size(length), conv in b"di")
                if arg == 0 and conv in b"xX":
                    spec = spec.replace(b"#", b"")
            # bytes formatting operates on one previously decoded value.
            item = (spec + conv) % arg
            if conv == b"o" and b"#" in flags:
                item = item.replace(b"0o", b"0", 1)
            out.extend(item)
            limited(len(out))
        if name in ("printf", "fprintf"):
            (self.stdout if name == "printf" else self.files[dest]).write(out)
        elif count:
            self.machine.mem_write(dest, bytes(out[:count-1]) + b"\0")
        return len(out)

    def store(self, address, value, size):
        self.machine.mem_write(address, integer(value, size).to_bytes(size, "little"))

    def scan(self, name, source, count, fmt, pop):
        file = (self.stdin if name == "scanf" else self.files[source]
                if name == "fscanf" else File(self.string(source)))
        data = file.unread()
        pos = i = done = 0
        end = False
        while i < len(fmt):
            if fmt[i] in b"\t\n\v\f\r ":
                i += 1
                pos = re.compile(rb"\s*").match(data, pos).end()
                end = pos == len(data)
                continue
            if fmt[i] != 37 or fmt[i:i+2] == b"%%":
                if pos == len(data):
                    end = True
                    break
                if fmt[i] != data[pos]:
                    break
                i += 2 if fmt[i] == 37 else 1
                pos += 1
                continue
            match = SCAN.match(fmt, i)
            if not match:
                raise NotImplementedError("unmodeled input conversion")
            skip, width, length, conv = match.groups()
            i = match.end()
            if conv == b"n":
                self.store(pop(), pos, self.size(length))
                continue
            if conv != b"c" and not conv.startswith(b"["):
                pos = re.compile(rb"\s*").match(data, pos).end()
            if pos == len(data):
                end = True
                break
            n = limited(int(width) if width else 1 if conv == b"c" else MAX)
            chunk = data[pos:pos+n]
            if conv == b"c":
                if len(chunk) != n:
                    end = True
                    break
                value = chunk
            else:
                if conv.startswith(b"["):
                    pat = conv + b"+"
                elif conv == b"s":
                    pat = rb"\S+"
                else:
                    pat = INTEGER.get(conv.lower(), FLOAT)
                token = re.match(pat, chunk)
                if not token:
                    break
                value = token[0]
            pos += len(value)
            end = pos == len(data) and len(value) < n
            if skip:
                continue
            ptr = pop()
            if conv == b"c" or conv == b"s" or conv.startswith(b"["):
                self.machine.mem_write(ptr, value + (b"" if conv == b"c" else b"\0"))
            elif conv.lower() in INTEGER:
                base = {b"d": 10, b"u": 10, b"x": 16, b"o": 8, b"i": 0}[conv.lower()]
                if not base and value.lstrip(b"+-").startswith(b"0") and b"x" not in value.lower():
                    base = 8
                self.store(ptr, int(value, base), self.size(length))
            else:
                x = float.fromhex(value.decode()) if b"x" in value.lower() else float(value)
                self.machine.mem_write(ptr, struct.pack("<d" if length else "<f", x))
            done += 1
        file.read(pos)
        if end:
            file.eof = True
        return -1 if end and not done else done

    def wide_string(self, address):
        data = bytearray()
        while len(data) < MAX:
            unit = bytes(self.machine.mem_read(address + len(data), 2))
            if unit == bytes(2):
                return data.decode("utf-16-le").encode()
            data.extend(unit)
        raise ValueError("unterminated wide string")

    def call(self, name, a, b, c, d):
        m = self.machine
        if name == "__acrt_iob_func":
            return self.handles[a]
        if name.endswith("printf"):
            return self.display(*self.format_args(name, a, b, c, d))
        if name.endswith("scanf"):
            return self.scan(*self.format_args(name, a, b, c, d))
        if name == "fflush":
            return 0
        if name == "getchar":
            return self.stdin.get()
        if name == "putchar":
            self.stdout.write(bytes([a & 255]))
            return a & 255
        if name == "puts":
            self.stdout.write(self.string(a) + b"\n")
            return 0
        if name in ("fileno", "_fileno"):
            if a not in self.files:
                return -1
            if a not in self.descriptors:
                self.descriptors[a] = 3 + len(self.descriptors)
            return self.descriptors[a]
        if name == "_get_osfhandle":
            return next((p for p, fd in self.descriptors.items()
                         if fd == a and p in self.files), -1)
        if name in ("fopen", "_wfopen", "freopen", "tmpfile"):
            read = self.wide_string if name == "_wfopen" else self.string
            path = read(a) if name != "tmpfile" else None
            mode = read(b) if path else b"wb+"
            if name == "freopen":
                self.files.pop(c)
            if path is None:
                data = bytearray()
            else:
                if (path in self.paths and b"x" in mode or
                        path not in self.paths and mode.startswith(b"r")):
                    return 0
                data = self.paths.setdefault(path, bytearray())
                if mode.startswith(b"w"):
                    data.clear()
            handle = c if name == "freopen" else self.rt.allocate(8)
            self.files[handle] = File(data, mode.startswith(b"a"))
            return handle
        if name == "remove":
            return -1 if self.paths.pop(self.string(a), None) is None else 0
        if name == "rename":
            if self.string(a) not in self.paths:
                return -1
            self.paths[self.string(b)] = self.paths.pop(self.string(a))
            return 0
        if name == "fclose":
            self.files.pop(a)
            return 0
        if name in ("setbuf", "setvbuf", "ferror"):
            if a not in self.files:
                raise ValueError("unknown guest stream")
            return 0
        if name == "feof":
            return int(self.files[a].eof)
        if name == "clearerr":
            self.files[a].eof = False
            return 0
        if name in ("fputc", "putc"):
            self.files[b].write(bytes([a & 255]))
            return a & 255
        if name in ("getc", "fgetc"):
            return self.files[a].get()
        if name == "ungetc":
            f = self.files[b]
            if a & 0xffffffff == 0xffffffff or f.pushed is not None:
                return -1
            f.pushed = a & 255
            f.eof = False
            return f.pushed
        if name == "fputs":
            self.files[b].write(self.string(a))
            return 0
        if name == "fgets":
            f = self.files[c]
            line = bytearray()
            for _ in range(limited(b)-1):
                x = f.get()
                if x < 0:
                    if not line:
                        return 0
                    break
                line.append(x)
                if x == 10:
                    break
            m.mem_write(a, bytes(line) + b"\0")
            return a
        if name in ("fread", "fwrite"):
            if not (b and c):
                return 0
            if name == "fwrite":
                self.files[d].write(bytes(m.mem_read(a, limited(b*c))))
                return c
            data = self.files[d].read(b*c)
            if data:
                m.mem_write(a, data)
            return len(data) // b
        if name == "rewind":
            self.files[a].seek(0)
            return 0
        if name in ("ftell", "_ftelli64"):
            return self.files[a].tell()
        if name == "fgetpos":
            self.store(b, self.files[a].tell(), 8)
            return 0
        if name == "fsetpos":
            self.files[a].seek(int.from_bytes(m.mem_read(b, 8), "little"))
            return 0
        if name in ("fseek", "_fseeki64"):
            f = self.files[a]
            width = 8 if name == "_fseeki64" else self.size(b"l")
            pos = (0, f.tell(), len(f.data))[c] + integer(b, width, True)
            if pos < 0:
                return -1
            f.seek(pos)
            return 0
        raise NotImplementedError("unmodeled import " + name)
