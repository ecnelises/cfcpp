/* cf-test
purpose = "Resume a caller from a distinct translation unit using the shared jump buffer type."
clauses = ["csetjmp.syn", "basic.link"]
mode = "run"
result = 42
units = ["units/jump.cc"]
*/
#include <csetjmp>

void cross(std::jmp_buf, int);
int main() {
  std::jmp_buf env;
  switch (setjmp(env)) {
  case 0:
    cross(env, 42);
    return 1;
  case 42:
    return 42;
  default:
    return 2;
  }
}
