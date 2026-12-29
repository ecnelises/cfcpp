#pragma once
#include <stdint.h>
#include <stdlib.h>

using _beginthread_proc_type = void(__cdecl *)(void *);
using _beginthreadex_proc_type = unsigned(__stdcall *)(void *);

extern "C" {
uintptr_t _beginthread(_beginthread_proc_type, unsigned, void *);
uintptr_t _beginthreadex(void *, unsigned, _beginthreadex_proc_type, void *,
                         unsigned, unsigned *);
void _endthread();
void _endthreadex(unsigned);
int _getpid();
[[noreturn]] void _exit(int);
void _cexit();
void _c_exit();
}
