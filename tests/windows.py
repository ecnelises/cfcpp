#!/usr/bin/env python3
"""Run the Windows host tools and their PE output in a clean directory."""
import argparse
from contextlib import chdir
import ctypes
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile


def run(*command, data=b"", expected=0, env=None, stderr=False):
    p = subprocess.run(command, input=data, capture_output=True, timeout=60, env=env)
    if p.returncode != expected:
        raise RuntimeError(f"{p.args} returned {p.returncode}, expected {expected}\n"
                           f"{p.stdout[:1500]!r}\n{p.stderr[:1500]!r}")
    return p.stderr if stderr else p.stdout


def check_imports(driver, exe, host):
    # An ordinary link consumes the prebuilt imports with one linker
    # invocation. Link a PE for each architecture, run only the host one.
    for target, machine in (("x86_64-windows-gnu", 0x8664), ("aarch64-windows", 0xaa64)):
        log = run(driver, "-v", "--target=" + target, "-", "-o", exe,
                  data=b"int main() { return 42; }", stderr=True)
        assert b"/def:" not in log and log.count(b"cfcpp-imports") == 3, log
        image = exe.read_bytes()
        pe, = struct.unpack_from("<I", image, 60)
        assert struct.unpack_from("<H", image, pe + 4)[0] == machine
        if target == host:
            run(exe, expected=42)

    # Relocating a standalone driver without its import libraries
    # must still work. Resolve resources relative to the copy.
    root = Path("relocated driver").resolve()
    copy = root / "bin" / driver.name
    copy.parent.mkdir(parents=True)
    shutil.copyfile(driver, copy)
    resources = root / "lib/cfcpp"
    (resources / "c++/include").mkdir(parents=True)
    defs = resources / "runtime/windows"
    shutil.copytree(Path(__file__).resolve().parents[1] / "lib/runtime/windows", defs)
    log = run(copy, "-v", "-", "-o", exe, data=b"int main() { return 42; }", stderr=True)
    assert log.count(b"/def:") == 3, log
    run(exe, expected=42)

    # Only one definition changed. Require the additional import so that
    # accidentally using a stale library fails at link time.
    shutil.copytree(driver.parent / "cfcpp-imports", copy.parent / "cfcpp-imports")
    with (defs / "kernel32.def").open("ab") as f:
        f.write(b"\n    GetCurrentProcessId\n")
    source = b"""
extern "C" __declspec(dllimport) unsigned GetCurrentProcessId();
int main() { return GetCurrentProcessId() ? 42 : 1; }
"""
    log = run(copy, "-v", "-", "-o", exe, data=source, stderr=True)
    assert log.count(b"/def:") == 1 and b"kernel32.def" in log, log
    run(exe, expected=42)
    linker, _ = json.JSONDecoder().raw_decode(log.decode())
    for flag in ("--ld=" + linker, "--resource-dir=" + str(resources)):
        log = run(copy, flag, "-v", "-", "-o", exe, data=source, stderr=True)
        assert log.count(b"/def:") == 3, log
        run(exe, expected=42)


def check_startup(driver, exe, *flags):
    # Neither the driver nor the linker sees the original IR here.
    units = [b"""
extern "C" int puts(const char *);
int calls;
int seed() { ++calls; return 41; }
int value = seed();
struct First {
  const char *name;
  ~First() { puts(name); }
};
First global{"global"};
int get() {
  static First local{"local"};
  thread_local First per_thread{"thread 1"};
  return calls + value;
}
""", b"""
#include <cstdlib>
#include <cstdio>
int get();
void before() { std::puts("before"); }
void after() { std::puts("after"); }
struct Second { ~Second() { std::puts("thread 2"); } };
int main(int argc, char **argv) {
  if (argc != 2 || argv[2] || std::atexit(before)) return 1;
  int result = get();
  thread_local Second other;
  if (std::atexit(after)) return 2;
  std::puts(argv[1]);
  return result;
}
"""]
    objects = ["first unit.obj", "second unit.obj"]
    for opt in ("-O0", "-O2"):
        for name, source in zip(objects, units):
            run(driver, *flags, opt, "-c", "-", "-o", name, data=source)
        for order in (objects, objects[::-1]):
            run(driver, *flags, *order, "-o", exe)
            assert run(exe, "two units", expected=42).splitlines() == [
                b"two units", b"thread 2", b"thread 1", b"after", b"local", b"before", b"global"]


def check_exception_objects(driver, exe, target):
    root = Path(__file__).resolve().parent
    source = root / "abi/windows_try.cpp"
    language = root / "conformance/cases/language"
    # The pointer thrower and handler must not see each other's definitions.
    pairs = [(("-DPROVIDER", source), source),
             ((language / "units/catch_pointer_dispatch.cc",),
              language / "catch-pointer-units.cpp")]
    for name in ("handler", "base", "replacement", "nested"):
        pairs.append(((language / f"units/virtual_dtor_{name}.cc",),
                      language / f"virtual-dtor-{name}.cpp"))
    objects = ["provider.obj", "client.obj"]
    for provider, client in pairs:
        for opt in ("-O0", "-O2"):
            run(driver, target, opt, "-c", *provider, "-o", objects[0])
            run(driver, target, opt, "-c", client, "-o", objects[1])
            for order in (objects, objects[::-1]):
                run(driver, target, *order, "-o", exe)
                run(exe, expected=42)


def check_dll_lifetime(driver, exe, target):
    # Load the same image twice to catch missing termination and stale
    # initialization state. Keep DllMain free of calls under the loader lock.
    library = b"""
int *log;
int state;
struct Global {
  Global() { state = 4; }
  ~Global() { if (log) *log += 2; }
} global;
extern "C" int __stdcall DllMain(void *, unsigned long why, void *) {
  if (why == 1) state *= 10;
  if (why == 0 && log) *log = state;
  return 1;
}
extern "C" __declspec(dllexport) int observe(int *p) {
  log = p;
  return state;
}
"""
    client = br"""
using Observer = int (*)(int *);
extern "C" {
__declspec(dllimport) void *__stdcall LoadLibraryW(const wchar_t *);
__declspec(dllimport) Observer __stdcall GetProcAddress(void *, const char *);
__declspec(dllimport) int __stdcall FreeLibrary(void *);
}
int main() {
  for (int i = 0; i < 2; ++i) {
    int value = 0;
    void *lib = LoadLibraryW(L".\\life cycle.dll");
    if (!lib) return 1;
    auto observe = GetProcAddress(lib, "observe");
    if (!observe || observe(&value) != 40 || value) return 2;
    if (!FreeLibrary(lib) || value != 42) return 3;
  }
  return 42;
}
"""
    for opt in ("-O0", "-O2"):
        run(driver, target, opt, "-shared", "-o", "life cycle.dll", "-", data=library)
        run(driver, target, opt, "-o", exe, "-", data=client)
        run(exe, expected=42)


def check_dll_thread_lifetime(driver, exe, target):
    # A thread finalizer in an unloaded DLL cannot remain in the EXE's
    # exit list. The loader must drain it before the DLL's static objects.
    library = b"""
int *log;
struct Global {
  ~Global() { if (log) *log = *log * 10 + 4; }
} global;
struct PerThread {
  int *p;
  ~PerThread() { if (p) *p = *p * 10 + 2; }
};
extern "C" __declspec(dllexport) int observe(int *p) {
  thread_local PerThread item{};
  if (item.p) return 1;
  log = item.p = p;
  return 42;
}
"""
    client = br"""
using Observer = int (*)(int *);
extern "C" {
__declspec(dllimport) void *__stdcall LoadLibraryW(const wchar_t *);
__declspec(dllimport) Observer __stdcall GetProcAddress(void *, const char *);
__declspec(dllimport) int __stdcall FreeLibrary(void *);
}
int main() {
  for (int i = 0; i < 2; ++i) {
    int value = 0;
    auto dll = LoadLibraryW(L".\\threads.dll");
    if (!dll) return 1;
    auto observe = GetProcAddress(dll, "observe");
    if (!observe || observe(&value) != 42 || value) return 2;
    if (!FreeLibrary(dll) || value != 24) return 3;
  }
  return 42;
}
"""
    for opt in ("-O0", "-O2"):
        run(driver, target, opt, "-o", exe, "-", data=client)
        run(driver, target, opt, "-c", "-", "-o", "threads.obj", data=library)
        for source in ("-", "threads.obj"):
            run(driver, target, opt, "-shared", "-o", "threads.dll", source,
                data=library if source == "-" else b"")
            run(exe, expected=42)


def check_ucrt_numbers(driver, exe, target):
    source = br"""
#include <bit>
#include <float.h>
#include <intrin.h>
#include <stdint.h>

static int classify() {
  struct Row {
    uint64_t binary64;
    uint32_t binary32;
    int classification;
  };
  const Row rows[] = {
      {0x7ff0000000000001ULL, 0x7f800001U, _FPCLASS_SNAN},
      {0x7ff8000000000000ULL, 0x7fc00000U, _FPCLASS_QNAN},
      {0xfff0000000000000ULL, 0xff800000U, _FPCLASS_NINF},
      {0xbff0000000000000ULL, 0xbf800000U, _FPCLASS_NN},
      {0x8000000000000001ULL, 0x80000001U, _FPCLASS_ND},
      {0x8000000000000000ULL, 0x80000000U, _FPCLASS_NZ},
      {0, 0, _FPCLASS_PZ},
      {1, 1, _FPCLASS_PD},
      {0x3ff0000000000000ULL, 0x3f800000U, _FPCLASS_PN},
      {0x7ff0000000000000ULL, 0x7f800000U, _FPCLASS_PINF}};
  for (int i = 0; i != 10; ++i) {
    if (_fpclass(std::bit_cast<double>(rows[i].binary64)) != rows[i].classification)
      return i + 1;
    if (_fpclassf(std::bit_cast<float>(rows[i].binary32)) != rows[i].classification)
      return i + 11;
  }
  return 0;
}

static bool product(uint64_t a, uint64_t b, uint64_t lo, uint64_t hi) {
  uint64_t result = ~hi;
  return _umul128(a, b, &result) == lo && result == hi && __umulh(a, b) == hi;
}

int main() {
  if (int error = classify()) return error;
  constexpr auto m = UINT64_MAX;
  if (!product(0, m, 0, 0) || !product(m, 1, m, 0)) return 21;
  if (!product(m, m, 1, m - 1)) return 22;
  if (!product(1ULL << 32, 1ULL << 32, 0, 1)) return 23;
  if (!product(0x123456789abcdef0ULL, 0xfedcba9876543210ULL,
               0x236d88fe5618cf00ULL, 0x121fa00ad77d7422ULL)) return 24;
  return 42;
}
"""
    for opt in ("-O0", "-O2"):
        run(driver, target, opt, "-o", exe, "-", data=source)
        run(exe, expected=42)


def check_ucrt_time(driver, exe, target):
    source = br"""
#include <ctime>
#include <time.h>
#include <cstring>
#include <cerrno>

int main() {
  const time_t when = 1709164800; // 2024-02-29 00:00:00 UTC
  tm utc = {}, local = {}, expected = {};
  errno_t rc = _localtime64_s(&expected, &when);
  if (rc) return 1;
#if _CRT_USE_CONFORMING_ANNEX_K_TIME
  if (gmtime_s(&when, &utc) != &utc || localtime_s(&when, &local) != &local)
    return 2;
#else
  if (gmtime_s(&utc, &when) || localtime_s(&local, &when))
    return 3;
#endif
  if (utc.tm_year != 124 || utc.tm_mon != 1 || utc.tm_mday != 29 ||
      utc.tm_hour || utc.tm_min || utc.tm_sec || utc.tm_wday != 4 ||
      utc.tm_yday != 59 || utc.tm_isdst) return 4;
  if (local.tm_year != expected.tm_year || local.tm_mon != expected.tm_mon ||
      local.tm_mday != expected.tm_mday || local.tm_hour != expected.tm_hour ||
      local.tm_min != expected.tm_min || local.tm_sec != expected.tm_sec ||
      local.tm_isdst != expected.tm_isdst) return 5;

  // Compare the near-epoch boundary to this host's UCRT. Some
  // implementations permit a short interval before midnight UTC.
  const time_t last_second = -1;
  rc = _gmtime64_s(&expected, &last_second);
#if _CRT_USE_CONFORMING_ANNEX_K_TIME
  if (gmtime_s(&last_second, &utc) != (rc ? nullptr : &utc)) return 9;
#else
  if (gmtime_s(&utc, &last_second) != rc) return 10;
#endif
  if (!rc && (utc.tm_year != 69 || utc.tm_mon != 11 || utc.tm_mday != 31 ||
              utc.tm_hour != 23 || utc.tm_min != 59 || utc.tm_sec != 59))
    return 11;

  const time_t before_epoch = -2147483648LL;
#if _CRT_USE_CONFORMING_ANNEX_K_TIME
  if (gmtime_s(&before_epoch, &utc) != nullptr) return 6;
#else
  if (gmtime_s(&utc, &before_epoch) != EINVAL) return 7;
#endif
  return utc.tm_year == -1 && utc.tm_sec == -1 ? 42 : 8;
}
"""
    for opt in ("-O0", "-O2"):
        for annex_k in ("0", "1"):
            flag = "-D_CRT_USE_CONFORMING_ANNEX_K_TIME=" + annex_k
            run(driver, target, opt, flag, "-o", exe, "-", data=source)
            run(exe, expected=42)

    reentrant = br"""
#include <time.h>
int main() {
  const time_t when = 1709164800;
  tm a{}, b{};
  if (localtime_r(&when, &a) != &a || gmtime_r(&when, &b) != &b)
    return 1;
  if (b.tm_year != 124 || b.tm_mon != 1 || b.tm_mday != 29 || b.tm_hour)
    return 2;
  if (mktime(&a) != when) return 3;
  const time_t too_large = 9223372036854775807LL;
  if (gmtime_r(&too_large, &b)) return 4;
  return localtime_r(&too_large, &a) ? 5 : 42;
}
"""
    for year in ("20", "23", "26"):
        flags = ["-std=c++" + year]
        if year == "26":
            flags.append("-D_CRT_DECLARE_NONSTDC_NAMES=0")
        for annex_k in ("0", "1"):
            run(driver, target, *flags, "-D_CRT_USE_CONFORMING_ANNEX_K_TIME=" + annex_k,
                "-o", exe, "-", data=reentrant)
            run(exe, expected=42)

    strict = br"""
#define _CRT_DECLARE_NONSTDC_NAMES 0
#include <time.h>
int localtime_r, gmtime_r;
"""
    run(driver, target, "-std=c++23", "-fsyntax-only", "-", data=strict)

    calendar = br"""
#include <cwchar>
#include <ctime>
int main() {
  tm date{};
  date.tm_year = 124;
  date.tm_mon = 1;
  date.tm_mday = 29;
  wchar_t wide[32];
  char text[32];
  date.tm_isdst = -1;
  if (std::wcsftime(wide, 32, L"%F[%z%Z]", &date) != 12 ||
      std::wcscmp(wide, L"2024-02-29[]"))
    return 1;
  date.tm_isdst = 0;
  auto n = std::strftime(text, 32, "[%z]", &date);
#if __STDC_HOSTED__
  if (n != 7 || (text[1] != '+' && text[1] != '-') || text[6] != ']')
    return 2;
  if (std::wcsftime(wide, 32, L"[%z]", &date) != n)
    return 3;
  for (unsigned i = 0; i < n; ++i)
    if (wide[i] != text[i]) return 4;
#else
  if (n != 2 || text[0] != '[' || text[1] != ']' ||
      std::wcsftime(wide, 32, L"%Y[%z%Z]", &date) != 6 ||
      std::wcscmp(wide, L"2024[]"))
    return 5;
#endif
  return 42;
}
"""
    for level in ("-O0", "-O2"):
        for profile in ([], ["-ffreestanding"]):
            run(driver, target, level, *profile, "-o", exe, "-", data=calendar)
            run(exe, expected=42)

    wall_clock = br"""
extern "C" {
#include <sys/time.h>
}
#include <sys/time.h>
#include <cerrno>
#include <ctime>
static_assert(sizeof(timeval) == 8 && alignof(timeval) == 4);
static_assert(__is_same(decltype(timeval::tv_sec), long));
int main() {
  timeval tv = {17, 19};
  int zone = 0;
  if (gettimeofday(nullptr, nullptr) != -1 || errno != EINVAL) return 1;
  errno = 0;
  if (gettimeofday(&tv, &zone) != -1 || errno != EINVAL ||
      tv.tv_sec != 17 || tv.tv_usec != 19)
    return 2;
  auto before = time(nullptr);
  auto rc = gettimeofday(&tv, nullptr);
  if (before > LONG_MAX)
    return rc == -1 && errno == EOVERFLOW && tv.tv_sec == 17 && tv.tv_usec == 19 ? 42 : 5;
  if (rc) return 3;
  auto after = time(nullptr);
  if (tv.tv_sec < before || tv.tv_sec > after ||
      tv.tv_usec < 0 || tv.tv_usec >= 1000000)
    return 4;
  return 42;
}
"""
    for level in ("-O0", "-O2"):
        run(driver, target, level, "-o", exe, "-", data=wall_clock)
        run(exe, expected=42)


def check_ucrt_descriptors(driver, exe, target):
    source = Path(__file__).resolve().parent / "abi" / "windows_descriptors.cpp"
    for opt in ("-O0", "-O2"):
        run(driver, target, opt, source, "-o", exe)
        run(exe, expected=42)

    descriptors = br"""
#include <io.h>
int main() {
  return STDIN_FILENO == _fileno(stdin) && STDOUT_FILENO == _fileno(stdout) &&
         STDERR_FILENO == _fileno(stderr) ? 42 : 1;
}
"""
    run(driver, target, "-o", exe, "-", data=descriptors)
    run(exe, expected=42)

    # The prefixed CRT functions remain available with legacy names off.
    strict = br"""
#define _CRT_DECLARE_NONSTDC_NAMES 0
#include <stdio.h>
#include <io.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <share.h>
#include <direct.h>
#ifdef STDOUT_FILENO
#error Unexpected STDOUT_FILENO
#endif
#ifdef O_BINARY
#error Unexpected O_BINARY
#endif
#ifdef S_IFREG
#error Unexpected S_IFREG
#endif
int read, write, open, sopen, close, unlink, access;
int stat, fstat, mkdir, getcwd, rmdir, fileno;
int main() { return _fileno(stdout) == 1 ? 42 : 0; }
"""
    run(driver, target, "-o", exe, "-", data=strict)
    run(exe, expected=42)

    # Exercise the compatibility header alongside the C++ stream names.
    compat = br"""
#include <unistd.h>
#include <fstream>
int main() {
  if (STDOUT_FILENO != fileno(stdout) || getpid() <= 0) return 1;
  const char path[] = "compat";
  std::ofstream f;
  f.open(path, std::ios::binary);
  f.write("42", 2);
  f.close();
  if (!f || access(path, R_OK)) return 2;
  int fd = open(path, O_RDONLY | O_BINARY);
  char data[2]{};
  ssize_t count = read(fd, data, 2);
  if (count != 2 || data[1] != '2' || close(fd) || unlink(path)) return 3;
  return access(path, F_OK) == -1 ? 42 : 4;
}
"""
    run(driver, target, "-o", exe, "-", data=compat)
    run(exe, expected=42)


def check_ucrt_error_buffer(driver, exe, target):
    source = br"""
#include <sys/types.h>
#include <cstring>
#include <string.h>
#include <cerrno>
int main() {
  char buf[257] = {};
  buf[256] = 'X';
  errno_t status = ::strerror_s(buf, 256, EINVAL);
  if (status != 0 || !buf[0] || buf[256] != 'X') return 1;
  for (ssize_t i = 0; i != 256; ++i)
    if (!buf[i]) return std::strcmp(buf, std::strerror(EINVAL)) == 0 ? 42 : 2;
  return 3;
}
"""
    for opt in ("-O0", "-O2"):
        run(driver, target, opt, "-o", exe, "-", data=source)
        run(exe, expected=42)


def check_error_messages(driver, exe, target):
    # Compare native UTF-8 against the OS in its current UI language.
    source = b"""
#include <cerrno>
#include <cstdio>
#include <system_error>
extern "C" unsigned long GetLastError();
extern "C" void SetLastError(unsigned long);
int main() {
  auto &category = std::system_category();
  int codes[] = {0, 2, 5, 87, 112, 183, 10061, -1};
  for (int code : codes) {
    errno = EDOM;
    SetLastError(12345);
    auto message = category.message(code);
    if (GetLastError() != 12345 || errno != EDOM)
      return 1;
    std::puts(message.c_str());
  }
  return 42;
}
"""
    # ctypes.FormatError(0) can substitute the thread's last error.
    # Ask for code zero explicitly and use a caller-owned buffer.
    message = ctypes.WinDLL("kernel32", use_last_error=True).FormatMessageW
    buffer = ctypes.create_unicode_buffer(4096)
    expected = []
    for code in (0, 2, 5, 87, 112, 183, 10061):
        if not message(0x1200, None, code, 0, buffer, len(buffer), None):
            raise ctypes.WinError(ctypes.get_last_error())
        expected.append(buffer.value.rstrip("\r\n"))
    expected.append("Unknown error -1")
    for opt in ("-O0", "-O2"):
        run(driver, target, opt, "-o", exe, "-", data=source)
        actual = run(exe, expected=42).decode("utf-8").splitlines()
        assert actual == expected, (target, opt, expected, actual)


def check_executable_options(driver, exe, target):
    manifest = Path("driver settings.manifest")
    original = (Path(__file__).resolve().parents[1] / "src/tools/cfcpp.manifest").read_bytes()
    manifest.write_bytes(original)
    embed = "--windows-manifest=" + str(manifest)
    source = b"""
extern "C" int puts(const char *);
int main(int argc, char **argv) {
  if (argc != 2) return 1;
  puts(argv[1]);
  return 42;
}
"""
    run(driver, target, embed, "--stack-reserve=33554432", "-o", exe, "-", data=source)
    image = exe.read_bytes()
    pe, = struct.unpack_from("<I", image, 60)
    # SizeOfStackReserve is at byte 72 of the PE32+ optional header.
    assert struct.unpack_from("<Q", image, pe + 24 + 72) == (33554432,)
    word = "源 files \U0001f6a2 é"
    assert run(exe, word, expected=42).splitlines() == [word.encode("utf-8")]

    for args in ((embed, "-o", manifest), ("--windows-manifest=missing.manifest",),
                 ("--windows-manifest=",), (embed, "-c"), ("--stack-reserve=1", "-shared"),
                 ("--stack-reserve=0",), ("--stack-reserve=100K",),
                 ("--stack-reserve=18446744073709551616",),
                 ("--stack-reserve=1024", "--target=vm")):
        error = run(driver, target, "--json", *args, "-", data=source, expected=1, stderr=True)
        assert json.loads(error)["code"] == "E.driver.pe", (args, error)
    assert manifest.read_bytes() == original


def check_ucrt_bounded_strings(driver, exe, target):
    source = br"""
#include <cerrno>
#include <cstring>
#include <cwchar>
int main() {
  char s[6]{};
  wchar_t w[6]{};
  if (strcpy_s(s, "ab") || wcscpy_s(w, L"ab") ||
      strcat_s(s, "c") || wcscat_s(w, L"c") ||
      strncat_s(s, "def", 2) || wcsncat_s(w, L"def", 2))
    return 1;
  if (strnlen_s(s, 6) != 5 || wcsnlen_s(w, 6) != 5 ||
      strnlen_s(nullptr, 9) || wcsnlen_s(nullptr, 9))
    return 2;
  if (strncpy_s(s, "123456", _TRUNCATE) != STRUNCATE ||
      wcsncpy_s(w, L"123456", _TRUNCATE) != STRUNCATE ||
      std::strcmp(s, "12345") || std::wcscmp(w, L"12345"))
    return 3;
  if (memmove_s(s + 1, 5, s, 4) || wmemmove_s(w + 1, 5, w, 4))
    return 4;
  char copy[6];
  wchar_t wcopy[6];
  if (memcpy_s(copy, 6, s, 6) || wmemcpy_s(wcopy, 6, w, 6))
    return 5;
  char *p = nullptr;
  wchar_t *wp = nullptr;
  auto a = strtok_s(copy, "3", &p);
  auto b = wcstok_s(wcopy, L"3", &wp);
  if (!a || !b || std::strcmp(a, "112") || std::wcscmp(b, L"112"))
    return 6;
  a = strtok_s(nullptr, "3", &p);
  b = wcstok_s(nullptr, L"3", &wp);
  if (_strset(s, 'X') != s || _wcsset(w, L'X') != w ||
      _strnset(s, 'Y', 2) != s || _wcsnset(w, L'Y', 2) != w ||
      std::strcmp(s, "YYXXX") || std::wcscmp(w, L"YYXXX"))
    return 7;
  if (_strset_s(s, 'x') || _wcsset_s(w, L'x') ||
      _strnset_s(s, 'y', 3) || _wcsnset_s(w, L'y', 3) ||
      std::strcmp(s, "yyyxx") || std::wcscmp(w, L"yyyxx"))
    return 8;
  return a && b && a[0] == '4' && b[0] == L'4' ? 42 : 9;
}
"""
    explicit = br"""
#define _CRT_SECURE_CPP_OVERLOAD_SECURE_NAMES 0
#include <string.h>
#include <wchar.h>
int main() {
  char s[4];
  wchar_t w[4];
  rsize_t size = 4;
  return !strcpy_s(s, size, "42") && !wcscpy_s(w, size, L"42") &&
         strnlen_s(s, 1) == 1 && wcsnlen_s(w, 1) == 1 ? 42 : 1;
}
"""
    for data in (source, explicit):
        for level in ("-O0", "-O2"):
            run(driver, target, level, "-o", exe, "-", data=data)
            run(exe, expected=42)
    for macro, call, error in (
            ("__STDC_WANT_SECURE_LIB__", 'strcpy_s(s, 4, "42")', b"E.lookup.name"),
            ("_CRT_SECURE_CPP_OVERLOAD_SECURE_NAMES", 'wcscpy_s(w, L"42")', b"E.overload.none")):
        bad = (f"#define {macro} 0\n#include <string.h>\n"
               f"int f() {{ char s[4]; wchar_t w[4]; return {call}; }}")
        diagnostic = run(driver, target, "-fsyntax-only", "-", data=bad.encode(),
                         expected=1, stderr=True)
        assert error in diagnostic and call.split("(")[0].encode() in diagnostic, diagnostic


def check_ucrt_string_compare(driver, exe, target):
    for source in (br"""
#include <string.h>
int main() {
  if (_stricmp("Alpha", "ALPHA") != 0 || _stricmp("z", "B") <= 0 ||
      _strnicmp("xA", "XB", 1) || _strnicmp("xA", "XB", 2) >= 0)
    return 1;
  if (_wcsicmp(L"Api", L"aPI") || _wcsicmp(L"aa", L"ABC") >= 0 ||
      _wcsnicmp(L"nameA", L"NAMEB", 4) || _wcsnicmp(L"nameA", L"NAMEB", 5) >= 0)
    return 2;
  if (_wcsnicmp(L"123", L"", 0) || _strnicmp("a", "", 0))
    return 3;
  return 42;
}
""", br"""
#include <wchar.h>
int main() {
  return _wcsicmp(L"Lnk", L"LNK") == 0 && _wcsnicmp(L"Lib", L"LIN", 2) == 0 ? 42 : 1;
}
"""):
        for level in ("-O0", "-O2"):
            run(driver, target, level, "-o", exe, "-", data=source)
            run(exe, expected=42)


def check_ucrt_string_duplication(driver, exe, target):
    source = br"""
#include <string.h>
#include <wchar.h>
#include <stdlib.h>
int main() {
  char input[] = "ab\0cd";
  wchar_t text[] = L"\u65e5\u672c\0x";
  char *a = _strdup(input);
  char *b = strdup("");
  wchar_t *x = _wcsdup(L"");
  wchar_t *y = wcsdup(text);
  input[0] = 'c';
  text[1] = L'x';
  bool ok = a && b && x && y && !strcmp(a, "ab") && !*b &&
            !*x && !wcscmp(y, L"\u65e5\u672c");
  free(a);
  free(b);
  free(x);
  free(y);
  return ok ? 42 : 1;
}
"""
    for year in (20, 23, 26):
        for level in ("-O0", "-O2"):
            run(driver, target, f"-std=c++{year}", level, "-o", exe, "-", data=source)
            run(exe, expected=42)


def check_ucrt_environment(driver, exe, target):
    source = br"""
#include <stdlib.h>
#include <wchar.h>
#include <string.h>
int environment_entries() {
  auto narrow = [] { return _environ; }();
  auto wide = [] {
    _wgetenv(L"CFCPP_ENV_W");
    return _wenviron;
  }();
  bool a = false, b = false;
  if (narrow && wide) {
    for (; *narrow; ++narrow)
      if (!strcmp(*narrow, "CFCPP_ENV_A=env"))
        a = true;
    for (; *wide; ++wide)
      if (!wcscmp(*wide, L"CFCPP_ENV_W=\u6D4B\u8BD5"))
        b = true;
  }
  return int(a) + int(b);
}
int main(int argc, char **argv) {
  if (__argc != argc || __argv != argv || argc != 3 || __argv[argc] ||
      strcmp(__argv[1], "two words") || *__argv[2])
    return 8;
  if (&__argc != __p___argc() || &__argv != __p___argv() ||
      &__wargv != __p___wargv())
    return 9;
  char raw[] = {'a', 'b'};
  wchar_t wide[] = {L'x', L'y'};
  if (strnlen(raw, 2) != 2 || wcsnlen(wide, 2) != 2 ||
      strnlen(raw, 0) || wcsnlen(wide, 0) ||
      strnlen("a\0b", 3) != 1 || wcsnlen(L"a\0b", 3) != 1)
    return 1;
  const char *key = "CFCPP_ENV_A";
  const wchar_t *wkey = L"CFCPP_ENV_W";
  if (_putenv_s(key, "env") || _wputenv_s(wkey, L"\u6D4B\u8BD5"))
    return 2;
  if (&_environ != __p__environ() || &_wenviron != __p__wenviron() ||
      environment_entries() != 2)
    return 7;
  size_t n = 0, m = 0;
  if (getenv_s(&n, nullptr, 0, key) || n != 4 ||
      _wgetenv_s(&m, nullptr, 0, wkey) || m != 3)
    return 3;
  char a[4];
  wchar_t b[3];
  if (getenv_s(&n, a, 4, key) || n != 4 || strcmp(a, "env") ||
      _wgetenv_s(&m, b, 3, wkey) || m != 3 || wcscmp(b, L"\u6D4B\u8BD5"))
    return 4;
  auto current = _wgetenv(wkey);
  if (!current || wcscmp(current, b))
    return 5;
  if (_putenv("CFCPP_ENV_A=") || _wputenv(L"CFCPP_ENV_W=") ||
      getenv_s(&n, a, 4, key) || _wgetenv_s(&m, b, 3, wkey) ||
      n || m || *a || *b || _wgetenv(wkey) || getenv(key))
    return 6;
  if (environment_entries() != 0)
    return 8;
  return 42;
}
"""
    for year in (20, 23, 26):
        for level in ("-O0", "-O2"):
            run(driver, target, f"-std=c++{year}", level, "-o", exe, "-", data=source)
            run(exe, "two words", "", expected=42)


def check_ucrt_threads(driver, exe, target):
    # The UCRT exports both _Exit and _exit. The latter is available
    # without <process.h> and skips the normal termination handlers.
    immediate = b"""\
static_assert(_MAX_PATH == 260 && _MAX_DRIVE == 3 && _MAX_DIR == 256);
static_assert(_MAX_FNAME == 256 && _MAX_EXT == 256);
void normal_exit() { _exit(1); }
int main() {
  if (atexit(normal_exit)) return 2;
  _exit(42);
}
"""
    for header in (b"cstdlib", b"stdlib.h", b"process.h"):
        run(driver, target, "-O2", "-", "-o", exe,
            data=b"#include <" + header + b">\n" + immediate)
        run(exe, expected=42)

    source = Path(__file__).resolve().parent / "abi/windows_ucrt_threads.cpp"
    for order in ((), ("-DLIBRARY_FIRST",)):
        for level in ("-O0", "-O2"):
            run(driver, target, *order, level, source, "-o", exe)
            run(exe, expected=42)

    for level in ("-O0", "-O2"):
        run(driver, target, "-fms-extensions", "-DTEST_CONTENTION", level,
            source.with_name("msvc_interlocked.cpp"), "-o", exe)
        run(exe, expected=42)


def check_service_headers(driver, exe, target):
    source = Path(__file__).resolve().parent / "abi/windows_services.cpp"
    for order in ((), ("-DLIBRARY_FIRST",)):
        for level in ("-O0", "-O2"):
            run(driver, target, *order, level, source, "-o", exe)
            run(exe, expected=42)


def check_bootstrap_services(driver, exe, target):
    include = Path(__file__).resolve().parents[1] / "lib/runtime/windows/bootstrap"
    run(driver, target, "-o", "child process.exe", "-", data=b"int main(){return 42;}")
    source = br"""
#include <windows.h>
#include <bcrypt.h>
#include <fcntl.h>
#include <io.h>
int main() {
  LARGE_INTEGER frequency{};
  FILETIME start, end, kernel, user;
  if (!QueryPerformanceFrequency(&frequency) || frequency.QuadPart <= 0 ||
      !GetProcessTimes(GetCurrentProcess(), &start, &end, &kernel, &user))
    return 1;
  unsigned char byte;
  if (BCryptGenRandom(nullptr, &byte, 1, BCRYPT_USE_SYSTEM_PREFERRED_RNG))
    return 2;
  if (_setmode(_fileno(stdout), _O_BINARY) == -1 ||
      _wcsnicmp(L"path", L"PATH", 4) ||
      CompareStringOrdinal(L"abc", -1, L"ABC", -1, TRUE) != CSTR_EQUAL)
    return 3;
  wchar_t path[1024];
  if (!GetModuleFileNameW(nullptr, path, 1024))
    return 4;
  STARTUPINFOW info{};
  info.cb = sizeof(info);
  PROCESS_INFORMATION child{};
  wchar_t command[] = L"\"child process.exe\"";
  auto env = GetEnvironmentStringsW();
  if (!env || !CreateProcessW(nullptr, command, nullptr, nullptr, 0,
                              CREATE_UNICODE_ENVIRONMENT, env, nullptr, &info, &child))
    return 5;
  FreeEnvironmentStringsW(env);
  CloseHandle(child.hThread);
  DWORD result;
  bool ok = WaitForSingleObject(child.hProcess, 10000) == WAIT_OBJECT_0 &&
            GetExitCodeProcess(child.hProcess, &result);
  CloseHandle(child.hProcess);
  return ok ? int(result) : 6;
}
"""
    run(driver, target, "-I" + str(include), "-", "bcrypt.lib", "-o", exe, data=source)
    run(exe, expected=42)
    # Ninja may supply the complete import library name via -l.
    run(driver, target, "-I" + str(include), "-c", "-", "-o", "services.obj", data=source)
    for name in ("-lbcrypt.lib", "-lBCRYPT.LIB", "-l:bcrypt.lib"):
        run(driver, target, "services.obj", name, "-o", exe)
        run(exe, expected=42)
    run(driver, target, "services.obj", "-l:", "-o", exe, expected=1)


def check_junction(driver, exe, target):
    # This NTFS reparse point does not require symbolic-link privileges.
    import _winapi

    source = br"""
#include <filesystem>
namespace fs = std::filesystem;
int main() {
  // Exercise share roots without accessing a network resource.
  for (auto text : {L"C:\\file", L"\\\\?\\C:\\file", L"\\\\.\\C:\\file",
                    L"\\\\server\\share\\file",
                    L"\\\\?\\UNC\\server\\share\\file",
                    L"\\\\?\\unc\\server\\share\\file",
                    L"\\\\?\\Volume{abc}\\file"}) {
    fs::__path::Parts parts(text);
    if (parts.text.substr(fs::__fs::volume_end(parts)) != L"file")
      return 8;
  }
  fs::path link = L"views/alias";
  fs::path dir = L"\u76ee\u5f55";
  if (!fs::is_directory(link) || !fs::is_symlink(link) ||
      !fs::equivalent(fs::read_symlink(link), dir) ||
      !fs::equivalent(fs::canonical(link), dir))
    return 1;
  auto future = fs::weakly_canonical(link / "missing" / ".." / "later");
  if (future.filename() != "later" || !fs::equivalent(future.parent_path(), dir))
    return 2;
  unsigned count = 0;
  for (auto &item : fs::recursive_directory_iterator("views")) {
    if (!item.is_symlink())
      return 3;
    ++count;
  }
  if (count != 1)
    return 4;
  auto follow = fs::directory_options::follow_directory_symlink;
  count = 0;
  for (auto &item : fs::recursive_directory_iterator("views", follow)) {
    if (item.is_regular_file() && fs::equivalent(item.path(), dir / "payload"))
      ++count;
  }
  if (count != 1)
    return 5;
  if (fs::remove_all(link / "") != 1 || fs::exists(link))
    return 6;
  return fs::file_size(dir / "payload") == 2 ? 42 : 7;
}
"""
    with tempfile.TemporaryDirectory(dir=Path.cwd()) as work, chdir(work):
        root = Path.cwd()
        directory = root / "目录"
        directory.mkdir()
        payload = directory / "payload"
        payload.write_bytes(b"42")
        views = root / "views"
        views.mkdir()
        link = views / "alias"
        _winapi.CreateJunction(str(directory), str(link))
        run(driver, target, "-O2", "-o", exe, "-", data=source)
        run(exe, expected=42)
        assert not os.path.lexists(link)
        assert payload.read_bytes() == b"42"


def check_x64_scratch_registers(driver, exe, target):
    # Reuse arguments across an indirect call with register and stack
    # operands, then keep values live across a block copy and loop edges.
    program = b"""
using Word = unsigned long long;
using Fn = Word(*)(Word, Word, Word, Word, Word, Word, Word, Word);
Word weigh(Word a, Word b, Word c, Word d, Word e, Word f, Word g, Word h) {
  return a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7 + h * 8;
}
Fn volatile target = weigh;
Word across(Word x) {
  Word a = x + 1, b = x + 2, c = x + 3, d = x + 4;
  Word saved = a * b + c * d;
  Word y = target(d, c, b, a, d, c, b, a);
  return saved + y + weigh(a, b, c, d, a, b, c, d);
}
struct Block { Word data[8]; };
volatile int input = 3;
int main() {
  Word x = input;
  if (across(x) != 458) return 1;
  Block a{{x, 4, 5, 6, 7, 8, 9, 10}}, b{};
  Word before = a.data[0] * a.data[4];
  b = a;
  a.data[0] = 0;
  if (b.data[0] + b.data[7] + before != 34) return 2;
  int y = input;
  if ((y + y) * (y + y) + (y * 2) != 42) return 3;
  Word result = x;
  for (int i = 0; i != 3; ++i)
    result = result * 2 + (i == 1 ? 1 : 3);
  return result == 41 ? 42 : 4;
}
"""
    for level in ("-O0", "-O2"):
        run(driver, target, "-std=c++20", level, "-o", exe, "-", data=program)
        run(exe, expected=42)


def check(binary):
    driver = binary / "cfcpp.exe"
    host = json.loads(run(driver, "--version", "--json"))["host"]
    assert host in ("x86_64-windows-gnu", "aarch64-windows"), host
    with tempfile.TemporaryDirectory(prefix="cfcpp win ") as tmp, chdir(tmp):
        source = Path("源 file.cpp")
        source.write_bytes(b'#include <cstddef>\r\n'
                           b'static_assert(sizeof(std::size_t) == 8);\r\n'
                           b'int main(){return 6*7;}\r\n')
        # Locate resources relative to the tool, away from the source tree.
        env = dict(os.environ, SOURCE_DATE_EPOCH="0")
        macros = run(driver, "-E", "-", data=b"__DATE__ __TIME__\n", env=env)
        assert b'"Jan  1 1970" "00:00:00"' in macros
        scan = json.loads(run(binary / "cfcpp-scan-deps", "--format=full", source))
        assert scan["rules"][0]["primary-output"] == "源 file.obj"
        for year in (20, 23, 26):
            mode = f"-std=c++{year}"
            run(binary / "cfcpp-check", mode, source, env=env)
            ir = run(binary / "cfcpp-fe", mode, "--target=vm", source, env=env)
            optimized = run(binary / "cfcpp-opt", "-O2", "-", data=ir)
            report = json.loads(run(binary / "cfcpp-vm", "--json", "-", data=optimized))
            assert report["result"] == 42 and report["standard"] == f"c++{year}"
        data = bytes(range(256))
        Path("bytes").write_bytes(data)
        embed = (b'unsigned char bytes[] = {\n#embed "bytes"\n};\n'
                 b'int main(){return bytes[26] + bytes[16];}\n')
        obj = run(driver, "-std=c++26", "-c", "-o", "-", "-", data=embed)
        assert data in obj
        Path("binary input.obj").write_bytes(obj)
        exe = Path("原生 output.exe").resolve()
        run(driver, "-ffreestanding", "binary input.obj", "-o", exe)
        assert exe.read_bytes()[:2] == b"MZ"
        run(exe, expected=42)
        hosted = b"""
extern "C" int puts(const char*);
int read() { return 42; }
int value = read();
struct Final { ~Final() { puts("done"); } } final;
int main(int argc, char **argv) {
  if (argc != 2 || argv[2]) return 1;
  puts(argv[1]);
  return value;
}
"""
        run(driver, "-O2", "-o", exe, "-", data=hosted)
        assert run(exe, "a b", expected=42).splitlines() == [b"a b", b"done"]
        check_imports(driver, exe, host)
        check_startup(driver, exe)
        if host == "x86_64-windows-gnu":
            check_startup(driver, exe, "--target=x86_64-windows-msvc")
            for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                check_x64_scratch_registers(driver, exe, "--target=" + target)
                check_executable_options(driver, exe, "--target=" + target)
                check_ucrt_string_compare(driver, exe, "--target=" + target)
                check_ucrt_bounded_strings(driver, exe, "--target=" + target)
                check_ucrt_string_duplication(driver, exe, "--target=" + target)
                check_ucrt_environment(driver, exe, "--target=" + target)
                check_service_headers(driver, exe, "--target=" + target)
                check_ucrt_threads(driver, exe, "--target=" + target)
                check_bootstrap_services(driver, exe, "--target=" + target)
                check_exception_objects(driver, exe, "--target=" + target)
                check_dll_lifetime(driver, exe, "--target=" + target)
                check_dll_thread_lifetime(driver, exe, "--target=" + target)
                check_ucrt_descriptors(driver, exe, "--target=" + target)
                check_ucrt_error_buffer(driver, exe, "--target=" + target)
                check_ucrt_numbers(driver, exe, "--target=" + target)
                check_ucrt_time(driver, exe, "--target=" + target)
                check_error_messages(driver, exe, "--target=" + target)
                check_junction(driver, exe, "--target=" + target)
        run(driver, "-ffreestanding", "-c", "-", "-o", "value.obj",
            data=b"int seed(){return 42;} int n=seed(); int value(){return n;}")
        run(driver, "-ffreestanding", "-c", "-", "-o", "main.obj",
            data=b"int value(); int main(){return value();}")
        run(driver, "-ffreestanding", "value.obj", "main.obj", "-o", exe)
        run(exe, expected=42)
        failure = run(driver, "--ld=missing-link-tool.exe", source, "-o", exe, expected=1)
        assert not failure


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=Path("build/bin"))
    check(parser.parse_args().bin.resolve())
    print("Windows driver, VM, COFF and PE checks passed")
