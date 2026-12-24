#include <setjmp.h>

void cross(jmp_buf env, int value) { longjmp(env, value); }
