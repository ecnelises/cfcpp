// Run in an empty temporary directory with both Windows ABIs and the UCRT.
#include <stddef.h>
#include <stdio.h>
#include <sys/types.h>

#pragma pack(push, 1)
#include <sys/stat.h>
struct unaligned {
  char c;
  _dev_t dev;
};
#pragma pack(pop)
static_assert(sizeof(unaligned) == 5);
static_assert(alignof(struct _stat64) == 8);
static_assert(offsetof(struct _stat64, st_rdev) == 16);
static_assert(offsetof(struct _stat32i64, st_atime) == 32);
static_assert(offsetof(struct _stat64i32, st_atime) == 24);

#include <direct.h>
#include <errno.h>
#include <fcntl.h>
#include <io.h>
#include <malloc.h>
#include <share.h>
#include <stdint.h>

static int descriptor() {
  static_assert(sizeof(struct _stat32) == 36 && alignof(struct _stat32) == 4);
  static_assert(sizeof(struct _stat32i64) == 48);
  static_assert(sizeof(struct _stat) == 48 && sizeof(struct _stat64) == 56);
  static_assert(offsetof(struct _stat64, st_size) == 24);
  static_assert(offsetof(struct _stat64i32, st_size) == 20);
  static_assert(offsetof(struct _stat64i32, st_mtime) == 32);
  static_assert(offsetof(struct _stat64, st_mtime) == 40);
  const wchar_t *path = L"raw \u6587\u4ef6 \U0001F642.bin";
  int fd = _wopen(path, _O_BINARY | _O_RDWR | _O_CREAT | _O_EXCL,
                  _S_IREAD | _S_IWRITE);
  if (fd < 0 || _isatty(fd) || _get_osfhandle(fd) == -1)
    return 1;
  const char data[] = {'A', '\n', '\0', '\r', 'Z', '\032'};
  if (_write(fd, data, 6) != 6 || _commit(fd))
    return 2;
  if (_telli64(fd) != 6 || _filelength(fd) != 6 || !_eof(fd))
    return 3;
  int other = _dup(fd);
  if (other < 0 ||
      _lseeki64(other, (1LL << 33) + 9, SEEK_SET) != (1LL << 33) + 9 ||
      _telli64(fd) != (1LL << 33) + 9 || _filelengthi64(fd) != 6)
    return 4;
  if (_lseek(fd, 0, SEEK_SET) || _tell(other) || _eof(other))
    return 5;
  char buf[9] = {};
  if (_read(other, buf, 9) != 6 || _read(fd, buf, 1) || !_eof(fd))
    return 6;
  for (int i = 0; i < 6; ++i)
    if (data[i] != buf[i])
      return 7;
  struct _stat64 s{};
  if (_fstat64(fd, &s) || s.st_size != 6 || (s.st_mode & _S_IFMT) != _S_IFREG)
    return 8;
  if (_chsize_s(fd, 3) || _close(other) || _close(fd))
    return 9;
  if (_wstat64(path, &s) || s.st_size != 3 || s.st_mtime <= 0)
    return 10;
  int rd = -1;
  if (_wsopen_s(&rd, path, _O_RDONLY | _O_BINARY, _SH_DENYWR, 0) || rd < 0)
    return 11;
  if (_wopen(path, _O_WRONLY | _O_BINARY) >= 0 || errno != EACCES)
    return 12;
  if (_read(rd, buf, 9) != 3 || _close(rd) || _wunlink(path))
    return 13;
  if (_wstat64(path, &s) != -1 || errno != ENOENT)
    return 14;
  return 0;
}

static int legacy() {
  const char *path = "old spelling.txt";
  int a =
      open(path, O_WRONLY | O_CREAT | O_TRUNC | O_BINARY, S_IWRITE | S_IREAD);
  if (a < 0 || write(a, "hello\n", 6) != 6 || tell(a) != 6 || close(a))
    return 1;
  int b = sopen(path, O_RDONLY | O_BINARY, SH_DENYNO);
  if (b < 0 || isatty(b))
    return 2;
  struct stat st{};
  if (fstat(b, &st) || (st.st_mode & S_IFMT) != S_IFREG || st.st_size != 6)
    return 3;
  int c = dup(b);
  if (c < 0 || lseek(c, -2, SEEK_END) != 4 || tell(b) != 4)
    return 4;
  char s[4] = {};
  if (read(b, s, 3) != 2 || s[0] != 'o' || s[1] != '\n' || !eof(c))
    return 5;
  if (close(b) || close(c) || stat(path, &st) || st.st_size != 6)
    return 6;
  int d = open(path, O_RDONLY | O_BINARY);
  if (d < 0 || close(d) || unlink(path))
    return 7;
  return 0;
}

static int pipes() {
  int fds[2];
  if (_pipe(fds, 512, _O_BINARY | _O_NOINHERIT))
    return 1;
  struct _stat info{};
  if (_fstat(fds[0], &info) || (info.st_mode & _S_IFMT) != _S_IFIFO)
    return 2;
  int copy = _dup(fds[0]);
  if (copy == -1 || _dup2(fds[1], copy) || _close(fds[1]))
    return 3;
  if (_setmode(copy, _O_TEXT) != _O_BINARY || _write(copy, "a\nb", 3) != 3 ||
      _close(copy))
    return 4;
  char buffer[8] = {};
  if (_read(fds[0], buffer, 8) != 4 || buffer[0] != 'a' || buffer[1] != '\r' ||
      buffer[2] != '\n' || buffer[3] != 'b' || _read(fds[0], buffer, 8))
    return 5;
  if (_close(fds[0]))
    return 6;
  int temp =
      _open("temporary io.bin", _O_BINARY | _O_CREAT | _O_RDWR | _O_TEMPORARY,
            _S_IWRITE | _S_IREAD);
  if (temp < 0)
    return 7;
  FILE *file = _fdopen(temp, "w+b");
  if (!file)
    return 7;
  int fd = _dup(_fileno(file));
  if (fd == -1 || fclose(file))
    return 8;
  FILE *second = _fdopen(fd, "wb+");
  if (!second || fputc(42, second) != 42 || fflush(second) ||
      _filelength(fd) != 1)
    return 9;
  if (fclose(second))
    return 10;
  return 0;
}

static int alloc() {
  unsigned char *p = static_cast<unsigned char *>(_aligned_malloc(13, 64));
  if (!p || (reinterpret_cast<uintptr_t>(p) & 63) ||
      _aligned_msize(p, 64, 0) < 13)
    return 1;
  p[12] = 42;
  p = static_cast<unsigned char *>(_aligned_realloc(p, 1024, 128));
  if (!p || (reinterpret_cast<uintptr_t>(p) & 127) || p[12] != 42)
    return 2;
  _aligned_free(p);
  p = static_cast<unsigned char *>(_aligned_offset_malloc(96, 32, 7));
  if (!p || (reinterpret_cast<uintptr_t>(p + 7) & 31))
    return 3;
  _aligned_free(p);
  int *q = static_cast<int *>(_aligned_recalloc(nullptr, 48, sizeof(int), 32));
  if (!q || q[47] != 0)
    return 4;
  _aligned_free(q);
  void *r = malloc(117);
  if (!r || _msize(r) < 117)
    return 5;
  free(r);
  _aligned_free(nullptr);
  return 0;
}

static int direct() {
  const wchar_t *folder = L"wd \u76ee\u5f55";
  wchar_t cwd[1024];
  if (!_wgetcwd(cwd, 1024) || _wmkdir(folder) || _wchdir(folder))
    return 1;
  struct _stat32 info{};
  if (_wstat32(L".", &info) || (info.st_mode & _S_IFMT) != _S_IFDIR)
    return 2;
  int fd;
  if (_sopen_s(&fd, "check", _O_BINARY | _O_CREAT | _O_WRONLY | _O_EXCL,
               _SH_DENYNO, _S_IREAD | _S_IWRITE))
    return 3;
  if (_chsize(fd, 23) || _close(fd))
    return 4;
  if (_wrename(L"check", L"new name") || _waccess(L"new name", 6))
    return 5;
  struct _stat32i64 status{};
  if (_stat32i64("new name", &status) || status.st_size != 23 ||
      status.st_mtime <= 0)
    return 6;
  if (_wchmod(L"new name", _S_IREAD) || !_access_s("new name", 2))
    return 7;
  if (_chmod("new name", _S_IREAD | _S_IWRITE) || _wremove(L"new name"))
    return 8;
  if (_wchdir(cwd) || _wrmdir(folder) || !_waccess_s(folder, 0))
    return 9;
  return 0;
}

int main() {
  if (int rc = descriptor())
    return 50 + rc;
  if (int rc = legacy())
    return 70 + rc;
  if (int rc = pipes())
    return 90 + rc;
  if (int rc = alloc())
    return 110 + rc;
  if (int rc = direct())
    return 130 + rc;
  return 42;
}
