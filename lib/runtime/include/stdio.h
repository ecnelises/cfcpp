#pragma once
extern "C++" {
#include <cstdio>
#if (defined(__linux__) || defined(__APPLE__)) &&                              \
    (defined(_GNU_SOURCE) || defined(_DEFAULT_SOURCE) ||                       \
     defined(_DARWIN_C_SOURCE) ||                                              \
     (defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE >= 200809L))
extern "C" FILE *popen(const char *, const char *);
extern "C" int pclose(FILE *);
#endif

#if defined(_WIN32) && __STDC_HOSTED__
extern "C" {
int _fileno(FILE *);
FILE *_fdopen(int, const char *);
FILE *_wfdopen(int, const wchar_t *);
int _wrename(const wchar_t *, const wchar_t *);
int _wremove(const wchar_t *);
}
#if defined(_CRT_DECLARE_NONSTDC_NAMES) ? _CRT_DECLARE_NONSTDC_NAMES : !__STDC__
inline int fileno(FILE *f) { return _fileno(f); }
inline FILE *fdopen(int fd, const char *mode) { return _fdopen(fd, mode); }
#endif
#endif
}
