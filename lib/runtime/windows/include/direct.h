#pragma once
#include <stddef.h>

extern "C" {
int _mkdir(const char *);
int _wmkdir(const wchar_t *);
int _rmdir(const char *);
int _wrmdir(const wchar_t *);
int _chdir(const char *);
int _wchdir(const wchar_t *);
char *_getcwd(char *, int);
wchar_t *_wgetcwd(wchar_t *, int);
char *_getdcwd(int, char *, int);
wchar_t *_wgetdcwd(int, wchar_t *, int);
int _getdrive();
int _chdrive(int);
unsigned long _getdrives();
}

#if defined(_CRT_DECLARE_NONSTDC_NAMES) ? _CRT_DECLARE_NONSTDC_NAMES : !__STDC__
inline int mkdir(const char *path) { return _mkdir(path); }
inline int rmdir(const char *path) { return _rmdir(path); }
inline int chdir(const char *path) { return _chdir(path); }
inline char *getcwd(char *buf, int length) { return _getcwd(buf, length); }
#endif
