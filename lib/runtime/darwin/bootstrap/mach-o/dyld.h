#pragma once
#include <stdint.h>

// The bootstrap driver only needs its own executable path.
extern "C" int _NSGetExecutablePath(char *, uint32_t *);
