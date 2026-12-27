#pragma once
#include <windows.h>
#define BCRYPT_USE_SYSTEM_PREFERRED_RNG 2
using PUCHAR = unsigned char *;
extern "C" long BCryptGenRandom(void *, PUCHAR, ULONG, ULONG);
