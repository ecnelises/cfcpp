#pragma once
// Descriptor and directory operations provided by the Windows CRT.
#include <direct.h>
#include <io.h>

#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2
#define F_OK 0
#define W_OK 2
#define R_OK 4

extern "C" int _getpid();
#if defined(_CRT_DECLARE_NONSTDC_NAMES) ? _CRT_DECLARE_NONSTDC_NAMES : !__STDC__
inline int getpid() { return _getpid(); }
#endif
