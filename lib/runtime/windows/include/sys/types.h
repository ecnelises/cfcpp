#pragma once
#include <stddef.h>

// The UCRT file status and seek APIs use these types on both x64 ABIs.
// In particular, _off_t stays 32-bit even when pointers are 64-bit.
#ifndef _INO_T_DEFINED
#define _INO_T_DEFINED
typedef unsigned short _ino_t;
#endif
#ifndef _DEV_T_DEFINED
#define _DEV_T_DEFINED
typedef unsigned int _dev_t;
#endif
#ifndef _OFF_T_DEFINED
#define _OFF_T_DEFINED
typedef long _off_t;
#endif
#if defined(_CRT_DECLARE_NONSTDC_NAMES) ? _CRT_DECLARE_NONSTDC_NAMES : !__STDC__
typedef _ino_t ino_t;
typedef _dev_t dev_t;
typedef _off_t off_t;
// Signed byte counts for consumers using POSIX-style I/O declarations.
#ifndef _SSIZE_T_DEFINED
#define _SSIZE_T_DEFINED
typedef ptrdiff_t ssize_t;
#endif
#endif
