#pragma once
extern "C++" {
#include <cstdlib>
#if defined(__linux__) && (defined(_GNU_SOURCE) || defined(_DEFAULT_SOURCE) || \
                           (defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE >= 200809L))
extern "C" char *mkdtemp(char *);
#endif
}
