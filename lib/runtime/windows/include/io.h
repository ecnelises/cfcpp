#pragma once
#include <__cf/errno_t>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>

extern "C" {
int _access(const char *, int);
int _waccess(const wchar_t *, int);
errno_t _access_s(const char *, int);
errno_t _waccess_s(const wchar_t *, int);
int _chmod(const char *, int);
int _wchmod(const wchar_t *, int);
int _chsize(int, long);
errno_t _chsize_s(int, long long);
int _close(int);
int _commit(int);
int _creat(const char *, int);
int _wcreat(const wchar_t *, int);
int _dup(int);
int _dup2(int, int);
int _eof(int);
long _filelength(int);
long long _filelengthi64(int);
intptr_t _get_osfhandle(int);
int _isatty(int);
int _locking(int, int, long);
long _lseek(int, long, int);
long long _lseeki64(int, long long, int);
errno_t _mktemp_s(char *, size_t);
errno_t _wmktemp_s(wchar_t *, size_t);
int _open(const char *, int, ...);
int _wopen(const wchar_t *, int, ...);
int _open_osfhandle(intptr_t, int);
int _pipe(int *, unsigned, int);
int _read(int, void *, unsigned);
int _setmode(int, int);
int _sopen(const char *, int, int, ...);
int _wsopen(const wchar_t *, int, int, ...);
errno_t _sopen_s(int *, const char *, int, int, int);
errno_t _wsopen_s(int *, const wchar_t *, int, int, int);
long _tell(int);
long long _telli64(int);
int _umask(int);
errno_t _umask_s(int, int *);
int _unlink(const char *);
int _wunlink(const wchar_t *);
int _write(int, const void *, unsigned);
}

#if defined(_CRT_DECLARE_NONSTDC_NAMES) ? _CRT_DECLARE_NONSTDC_NAMES : !__STDC__
#include <__cf/windows_fileno>
#include <stdarg.h>

// Use functions for the non-prefixed spellings. Macros here would
// also rewrite names such as std::fstream::open and std::istream::read.
inline int access(const char *path, int mode) { return _access(path, mode); }
inline int chmod(const char *path, int mode) { return _chmod(path, mode); }
inline int chsize(int fd, long size) { return _chsize(fd, size); }
inline int close(int fd) { return _close(fd); }
inline int creat(const char *path, int mode) { return _creat(path, mode); }
inline int dup(int fd) { return _dup(fd); }
inline int dup2(int fd, int dest) { return _dup2(fd, dest); }
inline int eof(int fd) { return _eof(fd); }
inline long filelength(int fd) { return _filelength(fd); }
inline int isatty(int fd) { return _isatty(fd); }
inline int locking(int fd, int mode, long count) {
  return _locking(fd, mode, count);
}
inline long lseek(int fd, long offset, int origin) {
  return _lseek(fd, offset, origin);
}
inline int open(const char *path, int flags, ...) {
  if (!(flags & _O_CREAT))
    return _open(path, flags);
  va_list args;
  va_start(args, flags);
  int mode = va_arg(args, int);
  va_end(args);
  return _open(path, flags, mode);
}
inline int read(int fd, void *data, unsigned size) {
  return _read(fd, data, size);
}
inline int setmode(int fd, int mode) { return _setmode(fd, mode); }
inline int sopen(const char *path, int flags, int sharing, ...) {
  if (!(flags & _O_CREAT))
    return _sopen(path, flags, sharing);
  va_list args;
  va_start(args, sharing);
  int mode = va_arg(args, int);
  va_end(args);
  return _sopen(path, flags, sharing, mode);
}
inline long tell(int fd) { return _tell(fd); }
inline int umask(int mode) { return _umask(mode); }
inline int unlink(const char *path) { return _unlink(path); }
inline int write(int fd, const void *data, unsigned size) {
  return _write(fd, data, size);
}
#endif
