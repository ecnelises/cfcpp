#pragma once
#include <cstdio>
#if (defined(__linux__) || defined(__APPLE__)) &&                              \
    (defined(_GNU_SOURCE) || defined(_DEFAULT_SOURCE) ||                       \
     defined(_DARWIN_C_SOURCE) ||                                              \
     (defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE >= 200809L))
extern "C" FILE *popen(const char *, const char *);
extern "C" int pclose(FILE *);
#endif
