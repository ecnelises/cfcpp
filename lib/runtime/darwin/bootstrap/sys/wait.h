#pragma once
#include <sys/_types/_pid_t.h>

// The Darwin process ABI encodes the terminating signal in the low seven
// bits and the exit status in the next byte. The driver uses waitpid with
// no options and never requests events for stopped or continued children.
extern "C" pid_t waitpid(pid_t, int *, int);
#define WTERMSIG(status) ((status) & 127)
#define WIFEXITED(status) (WTERMSIG(status) == 0)
#define WEXITSTATUS(status) (((status) >> 8) & 255)
