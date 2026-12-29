#pragma once
#include <sys/types.h>

#define _S_IFMT 0xf000
#define _S_IFIFO 0x1000
#define _S_IFCHR 0x2000
#define _S_IFDIR 0x4000
#define _S_IFREG 0x8000
#define _S_IREAD 0x0100
#define _S_IWRITE 0x0080
#define _S_IEXEC 0x0040

// The first width describes the timestamps, the second the file size.
// Win64 uses 64-bit timestamps and a 32-bit _off_t by default.
#define _stat _stat64i32
#define _wstat _wstat64i32
#define _fstat _fstat64i32
#define _stati64 _stat64
#define _wstati64 _wstat64
#define _fstati64 _fstat64
#define __stat64 _stat64

#pragma pack(push, 8)
#define __CFCPP_STAT_FIELDS(Length, Time)                                      \
  _dev_t st_dev;                                                               \
  _ino_t st_ino;                                                               \
  unsigned short st_mode;                                                      \
  short st_nlink;                                                              \
  short st_uid;                                                                \
  short st_gid;                                                                \
  _dev_t st_rdev;                                                              \
  Length st_size;                                                              \
  Time st_atime;                                                               \
  Time st_mtime;                                                               \
  Time st_ctime

struct _stat32 {
  __CFCPP_STAT_FIELDS(_off_t, long);
};
struct _stat32i64 {
  __CFCPP_STAT_FIELDS(long long, long);
};
struct _stat64i32 {
  __CFCPP_STAT_FIELDS(_off_t, long long);
};
struct _stat64 {
  __CFCPP_STAT_FIELDS(long long, long long);
};
#if defined(_CRT_DECLARE_NONSTDC_NAMES) ? _CRT_DECLARE_NONSTDC_NAMES : !__STDC__
struct stat {
  __CFCPP_STAT_FIELDS(_off_t, long long);
};
#endif
#undef __CFCPP_STAT_FIELDS
#pragma pack(pop)

extern "C" {
int _stat32(const char *, struct _stat32 *);
int _wstat32(const wchar_t *, struct _stat32 *);
int _fstat32(int, struct _stat32 *);
int _stat32i64(const char *, struct _stat32i64 *);
int _wstat32i64(const wchar_t *, struct _stat32i64 *);
int _fstat32i64(int, struct _stat32i64 *);
int _stat64i32(const char *, struct _stat64i32 *);
int _wstat64i32(const wchar_t *, struct _stat64i32 *);
int _fstat64i32(int, struct _stat64i32 *);
int _stat64(const char *, struct _stat64 *);
int _wstat64(const wchar_t *, struct _stat64 *);
int _fstat64(int, struct _stat64 *);
}

#if defined(_CRT_DECLARE_NONSTDC_NAMES) ? _CRT_DECLARE_NONSTDC_NAMES : !__STDC__
#define S_IFMT _S_IFMT
#define S_IFIFO _S_IFIFO
#define S_IFCHR _S_IFCHR
#define S_IFDIR _S_IFDIR
#define S_IFREG _S_IFREG
#define S_IREAD _S_IREAD
#define S_IWRITE _S_IWRITE
#define S_IEXEC _S_IEXEC

inline int stat(const char *path, struct stat *out) {
  return _stat(path, reinterpret_cast<struct _stat *>(out));
}
inline int fstat(int fd, struct stat *out) {
  return _fstat(fd, reinterpret_cast<struct _stat *>(out));
}
#endif
