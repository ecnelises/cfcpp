"""Guest-only directory and file imports for the Darwin and Win32 tests.

Names, directory handles and data are local to one executable. No host
system call receives a guest path. ABI record layouts here are independent
of the C++ declarations used to compile the tests.
"""
from dataclasses import dataclass, field
import struct
import time


@dataclass(eq=False)
class Node:
    inode: int
    mode: int
    target: bytes = None
    data: bytearray = field(default_factory=bytearray)
    modified: int = field(default_factory=time.time_ns)
    directory_link: bool = False

    def resize(self, n):
        if self.mode & 0o040000:
            raise Failure(21)
        if not 0 <= n <= 1 << 20:
            raise Failure(27)
        del self.data[n:]
        if len(self.data) < n:
            self.data.extend(bytes(n - len(self.data)))
        self.modified = time.time_ns()

    def attributes(self):
        attr = 16 if self.directory_link or self.mode & 0o040000 else 32
        return attr | (1024 if self.target is not None else 0) | int(not self.mode & 0o222)


class Failure(Exception):
    """A modeled guest error number, using Darwin values."""


def utf16(text):
    return text.decode().encode("utf-16-le")


def windows_name(path):
    return b"C:" + path.replace(b"/", b"\\")


class Filesystem:
    def __init__(self, runtime):
        self.rt = runtime
        self.machine = runtime.machine
        self.windows = runtime.windows
        self.stdio = runtime.stdio
        self.cwd = b"/work"
        self.next_inode = 1
        self.nodes = {}
        self.handles = {}
        self.searches = {}
        for path in (b"/", self.cwd, b"/tmp"):
            self.create(path, 0o40755)

    def create(self, path, mode, target=None):
        if path in self.nodes:
            raise Failure(17)
        if len(self.nodes) >= 4096:
            raise ValueError("guest directory limit")
        node = Node(self.next_inode, mode, target)
        self.nodes[path] = node
        self.next_inode += 1
        return node

    def expand(self, path):
        if self.windows:
            path = path.replace(b"\\", b"/")
            if path[:2].upper() == b"C:":
                path = path[2:]
        return path

    def resolve(self, raw, *, follow=True, missing=False, lexical=False):
        if not raw:
            raise Failure(2)
        path = self.expand(raw)
        parts = [] if path.startswith(b"/") else self.cwd.split(b"/")[1:]
        rest = list(reversed(path.split(b"/")))
        hops = 0
        while rest:
            item = rest.pop()
            if item in (b"", b"."):
                continue
            if item == b"..":
                if parts:
                    parts.pop()
                continue
            candidate = b"/" + b"/".join(parts + [item])
            if not lexical:
                node = self.nodes.get(candidate)
                if node is None:
                    if missing and not rest:
                        return candidate
                    raise Failure(2)
                if node.target is not None and (follow or rest):
                    hops += 1
                    if hops > 40:
                        raise Failure(62)
                    path = self.expand(node.target)
                    if path.startswith(b"/"):
                        parts.clear()
                    rest.extend(reversed(path.split(b"/")))
                    continue
                if rest and not node.mode & 0o040000:
                    raise Failure(20)
            parts.append(item)
        return b"/" + b"/".join(parts)

    def links(self, node):
        return sum(n is node for n in self.nodes.values())

    def children(self, path):
        if not self.nodes[path].mode & 0o040000:
            raise Failure(20)
        if not self.nodes[path].mode & 0o400:
            raise Failure(13)
        prefix = path.rstrip(b"/") + b"/"
        return sorted((p[len(prefix):], n) for p, n in self.nodes.items()
                      if p.startswith(prefix) and p != path and b"/" not in p[len(prefix):])

    def erase(self, path):
        if self.nodes[path].mode & 0o040000 and self.children(path):
            raise Failure(66)
        if path in (self.cwd, b"/"):
            raise Failure(16)
        del self.nodes[path]

    def rename(self, src, dest):
        if self.nodes.get(dest) is self.nodes[src]:
            return
        if dest.startswith(src + b"/"):
            raise Failure(22)
        if dest in self.nodes:
            if bool(self.nodes[src].mode & 0o040000) != bool(self.nodes[dest].mode & 0o040000):
                raise Failure(20)
            self.erase(dest)
        for name in list(self.nodes):
            if name == src or name.startswith(src + b"/"):
                self.nodes[dest + name[len(src):]] = self.nodes.pop(name)
        if self.cwd == src or self.cwd.startswith(src + b"/"):
            self.cwd = dest + self.cwd[len(src):]

    def error(self, code):
        self.machine.mem_write(self.rt.threads.current.error, struct.pack("<I", code))

    def open(self, raw, mode):
        try:
            path = self.resolve(raw, follow=b"x" not in mode, missing=not mode.startswith(b"r"))
            if path in self.nodes:
                node = self.nodes[path]
                if b"x" in mode:
                    raise Failure(17)
                if node.mode & 0o040000:
                    raise Failure(21)
                if mode.startswith(b"w"):
                    node.resize(0)
                return node
            return self.create(path, 0o100644)
        except Failure as e:
            self.error(e.args[0])
            return None

    def call(self, name, a, b, c, d):
        try:
            read = self.stdio.string
            if name == "remove":
                self.erase(self.resolve(read(a), follow=False))
                return 0
            if name == "rename":
                self.rename(self.resolve(read(a), follow=False),
                            self.resolve(read(b), follow=False, missing=True))
                return 0
            if self.windows:
                return self.win32(name, a, b, c, d)
            return self.darwin(name, a, b, c, d)
        except Failure as e:
            code = e.args[0]
            if self.windows and name not in ("rename", "remove"):
                self.rt.threads.current.last_error = {
                    2: 2, 9: 6, 13: 5, 16: 32, 17: 183, 20: 267, 21: 5,
                    22: 87, 27: 112, 62: 1921, 66: 145
                }[code]
                return -1 if name in ("GetFileAttributesW", "CreateFileW", "FindFirstFileW") else 0
            self.error(code)
            return 0 if name in ("opendir", "realpath", "getcwd", "readdir") else -1

    def darwin(self, name, a, b, c, d):
        read, write = self.stdio.string, self.machine.mem_write
        if name in ("stat", "lstat"):
            n = self.nodes[self.resolve(read(a), follow=name == "stat")]
            data = bytearray(144)
            struct.pack_into("<IHHQ", data, 0, 1, n.mode, self.links(n), n.inode)
            struct.pack_into("<qq", data, 48, *divmod(n.modified, 10**9))
            struct.pack_into("<Q", data, 96, len(n.data))
            write(b, bytes(data))
            return 0
        if name == "statvfs":
            self.resolve(read(a))
            write(b, struct.pack("<5Q", 4096, 4096, 10000, 8000, 7500))
            return 0
        if name == "getcwd":
            if b <= len(self.cwd):
                raise Failure(34)
            write(a, self.cwd + bytes(1))
            return a
        if name == "realpath":
            write(b, self.resolve(read(a)) + bytes(1))
            return b
        if name == "readlink":
            if read(a) == b"/etc/localtime":
                target = b"/var/db/timezone/zoneinfo/America/Los_Angeles"
            else:
                target = self.nodes[self.resolve(read(a), follow=False)].target
                if target is None:
                    raise Failure(22)
            write(b, target[:c])
            return len(target[:c])
        if name == "mkdir":
            self.create(self.resolve(read(a), missing=True, follow=False), 0o40000 | (b & 0o7755))
            return 0
        if name in ("link", "symlink"):
            dest = self.resolve(read(b), missing=True, follow=False)
            if dest in self.nodes:
                raise Failure(17)
            if name == "link":
                self.nodes[dest] = self.nodes[self.resolve(read(a), follow=False)]
            else:
                self.create(dest, 0o120777, read(a))
            return 0
        if name == "truncate":
            self.nodes[self.resolve(read(a))].resize(b)
            return 0
        if name == "chmod":
            node = self.nodes[self.resolve(read(a))]
            node.mode = (node.mode & 0o170000) | (b & 0o7777)
            return 0
        if name in ("utimensat", "fchmodat"):
            if a & 0xffffffff != 0xfffffffe or d not in (0, 32):
                raise ValueError("unexpected Darwin at flags")
            node = self.nodes[self.resolve(read(b), follow=not d)]
            if name == "utimensat":
                _, omit, seconds, nanos = struct.unpack("<4q", self.machine.mem_read(c, 32))
                if omit != -2 or not 0 <= nanos < 10**9:
                    raise ValueError("unexpected Darwin timestamps")
                node.modified = seconds * 10**9 + nanos
            else:
                node.mode = (node.mode & 0o170000) | (c & 0o7777)
            return 0
        if name == "chdir":
            path = self.resolve(read(a))
            if not self.nodes[path].mode & 0o040000:
                raise Failure(20)
            self.cwd = path
            return 0
        if name == "opendir":
            entries = self.children(self.resolve(read(a)))
            handle = self.rt.allocate(1048)
            self.searches[handle] = iter(entries)
            return handle
        if name == "closedir":
            del self.searches[a]
            return 0
        if name == "readdir":
            entry = next(self.searches[a], None)
            if not entry:
                return 0
            text, node = entry
            if len(text) >= 1024:
                raise Failure(63)
            write(a, struct.pack("<QQHHB", node.inode, 0, 1048, len(text),
                                 node.mode >> 12) + text + bytes(1))
            return a

    def win_text(self, addr, capacity, raw):
        text = utf16(raw)
        size = len(text) // 2
        if size >= capacity:
            return size + 1
        self.machine.mem_write(addr, text + bytes(2))
        return size

    def win_entry(self, handle, output):
        entry = next(self.searches[handle], None)
        if entry is None:
            self.rt.threads.current.last_error = 18
            return 0
        name, node = entry
        raw = utf16(name)
        if len(raw) >= 520:
            raise ValueError("long WIN32_FIND_DATAW name")
        record = bytearray(592)
        struct.pack_into("<I", record, 0, node.attributes())
        record[44:44+len(raw)] = raw
        self.machine.mem_write(output, bytes(record))
        return 1

    def win32(self, name, a, b, c, d):
        read, write = self.stdio.wide_string, self.machine.mem_write
        arg = self.rt.argument
        epoch = 116444736000000000
        if name == "GetLastError":
            return self.rt.threads.current.last_error
        if name == "GetCurrentDirectoryW":
            return self.win_text(b, a, windows_name(self.cwd))
        if name == "SetCurrentDirectoryW":
            path = self.resolve(read(a))
            if not self.nodes[path].mode & 0o040000:
                raise Failure(20)
            self.cwd = path
            return 1
        if name == "GetTempPathW":
            return self.win_text(b, a, windows_name(b"/tmp/"))
        if name == "GetFullPathNameW":
            return self.win_text(c, b, windows_name(self.resolve(read(a), lexical=True)))
        if name == "GetDiskFreeSpaceExW":
            path = self.resolve(read(a))
            if not self.nodes[path].mode & 0o040000:
                raise Failure(20)
            for addr, blocks in ((b, 7500), (c, 10000), (d, 8000)):
                write(addr, struct.pack("<Q", blocks * 4096))
            return 1
        if name == "GetFileAttributesW":
            return self.nodes[self.resolve(read(a), follow=False)].attributes()
        if name == "CreateFileW":
            if c != 7 or d or arg(4) & 0xffffffff != 3 or arg(6):
                raise ValueError("unsupported CreateFileW arguments")
            flags = arg(5) & 0xffffffff
            if flags & ~0x00200000 != 0x02000000:
                raise ValueError("expected backup semantics")
            path = self.resolve(read(a), follow=not flags & 0x00200000)
            handle = self.rt.allocate(8)
            self.handles[handle] = (path, self.nodes[path], b)
            return handle
        if name == "CloseHandle" and a in self.handles:
            del self.handles[a]
            return 1
        if name == "GetFinalPathNameByHandleW":
            path = self.handles[a][0]
            return self.win_text(b, c, b"\\\\?\\" + windows_name(path))
        if name == "GetFileInformationByHandle":
            node = self.handles[a][1]
            ticks = node.modified // 100 + epoch
            write(b, struct.pack("<IQQQIIIIII", node.attributes(), 0, 0, ticks, 1, 0,
                                 len(node.data), self.links(node), 0, node.inode))
            return 1
        if name == "GetFileInformationByHandleEx":
            if b != 9 or d != 8:
                raise ValueError("expected FileAttributeTagInfo")
            node = self.handles[a][1]
            write(c, struct.pack("<II", node.attributes(), 0xa000000c if node.target else 0))
            return 1
        if name == "SetFileInformationByHandle":
            _, node, access = self.handles[a]
            if b != 0 or d != 40 or not access & 0x100:
                raise ValueError("expected FileBasicInfo and write access")
            attr, = struct.unpack("<I", self.machine.mem_read(c + 32, 4))
            node.mode = node.mode & ~0o222 if attr & 1 else node.mode | 0o222
            return 1
        if name == "SetFileTime":
            _, node, access = self.handles[a]
            if not access & 0x100 or b or c:
                raise ValueError("expected last write time")
            ticks, = struct.unpack("<Q", self.machine.mem_read(d, 8))
            node.modified = (ticks - epoch) * 100
            return 1
        if name == "SetFilePointerEx":
            if not self.handles[a][2] & 0x40000000 or c or d:
                raise ValueError("expected absolute file offset on writable file")
            write(a, struct.pack("<Q", b))
            return 1
        if name == "SetEndOfFile":
            size, = struct.unpack("<Q", self.machine.mem_read(a, 8))
            self.handles[a][1].resize(size)
            return 1
        if name == "CreateDirectoryW":
            self.create(self.resolve(read(a), missing=True, follow=False), 0o40777)
            return 1
        if name in ("CreateHardLinkW", "CreateSymbolicLinkW"):
            dest = self.resolve(read(a), missing=True, follow=False)
            if dest in self.nodes:
                raise Failure(17)
            if name == "CreateHardLinkW":
                self.nodes[dest] = self.nodes[self.resolve(read(b))]
            else:
                node = self.create(dest, 0o120777, read(b))
                node.directory_link = bool(c & 1)
            return 1
        if name == "DeviceIoControl":
            if b != 0x900a8 or c or d or arg(7):
                raise ValueError("expected FSCTL_GET_REPARSE_POINT")
            target = self.handles[a][1].target
            if target is None:
                raise Failure(22)
            text = utf16(target)
            size = len(text)
            data = (struct.pack("<I6HI", 0xa000000c, 12 + 2*size, 0,
                                0, size, size, size, 1) + text + text)
            if len(data) > arg(5) & 0xffffffff:
                raise ValueError("short reparse output")
            write(arg(4), data)
            write(arg(6), struct.pack("<I", len(data)))
            return 1
        if name in ("RemoveDirectoryW", "DeleteFileW"):
            path = self.resolve(read(a), follow=False)
            if bool(self.nodes[path].attributes() & 16) != (name == "RemoveDirectoryW"):
                raise Failure(20)
            self.erase(path)
            return 1
        if name == "MoveFileExW":
            if c != 1:
                raise ValueError("expected MOVEFILE_REPLACE_EXISTING")
            self.rename(self.resolve(read(a), follow=False),
                        self.resolve(read(b), follow=False, missing=True))
            return 1
        if name == "FindFirstFileW":
            pattern = self.expand(read(a))
            if not pattern.endswith(b"/*"):
                raise ValueError("expected wildcard directory search")
            path = self.resolve(pattern[:-1])
            items = self.children(path)
            if not items:
                raise Failure(2)
            handle = self.rt.allocate(8)
            self.searches[handle] = iter(items)
            self.win_entry(handle, b)
            return handle
        if name == "FindNextFileW":
            return self.win_entry(a, b)
        if name == "FindClose":
            del self.searches[a]
            return 1
