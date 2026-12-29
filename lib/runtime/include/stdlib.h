#pragma once
extern "C++" {
#include <cstdlib>
#ifdef _WIN32
#define _OUT_TO_DEFAULT 0
#define _OUT_TO_STDERR 1
#define _OUT_TO_MSGBOX 2
#define _REPORT_ERRMODE 3
#define _WRITE_ABORT_MSG 1
#define _CALL_REPORTFAULT 2
extern "C" int _set_error_mode(int);
extern "C" unsigned _set_abort_behavior(unsigned, unsigned);
#endif
#if defined(__linux__) && (defined(_GNU_SOURCE) || defined(_DEFAULT_SOURCE) || \
                           (defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE >= 200809L))
extern "C" char *mkdtemp(char *);
#endif
}
