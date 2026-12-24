/* cf-test
purpose = "Retain volatile local writes and changes to static objects while preserving unchanged locals."
clauses = ["csetjmp.syn"]
mode = "run"
result = 42
*/
#include <csetjmp>
int count;
static void write(volatile int &x, std::jmp_buf env) {
  x = 40;
  count = 1;
  std::longjmp(env, 27);
}
int main() {
  std::jmp_buf env;
  volatile int x = 0;
  int y = 1;
  if (!setjmp(env))
    write(x, env);
  return x + count + y;
}
