/* cf-test
purpose = "Call longjmp through a function pointer across recursive functions with live stack arguments."
clauses = ["csetjmp.syn", "headers", "expr.call"]
mode = "run"
result = 42
*/
#include <csetjmp>
#include <setjmp.h>
#include <type_traits>
static_assert(std::is_array_v<jmp_buf>);
static_assert(std::is_same_v<jmp_buf, std::jmp_buf>);
#if __cplusplus >= 202603L && __STDC_VERSION_SETJMP_H__ != 202311L
#error missing C23 setjmp header version
#endif
using Jump = void (*)(std::jmp_buf, int);
void recurse(unsigned n, Jump jump, jmp_buf env, int a, int b, int c, int d,
             int e, int f, int g, int h) {
  volatile int frame[53]{};
  frame[n % 53] = a;
  if (n)
    recurse(n - 1, jump, env, a, b, c, d, e, f, g, h);
  else
    jump(env, frame[0] + b + c + d + e + f + g + h);
}
int main() {
  jmp_buf e;
  switch (setjmp(e)) {
  case 0:
    recurse(16, &longjmp, e, 7, 2, 3, 4, 5, 6, 7, 8);
    return 1;
  case 42:
    return 42;
  default:
    return 2;
  }
}
