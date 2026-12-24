/* cf-test
purpose = "Return zero initially, then turn a zero jump value into one and preserve negative values."
clauses = ["csetjmp.syn"]
mode = "run"
result = 42
*/
#include <csetjmp>
void go(std::jmp_buf env, int n) { std::longjmp(env, n); }
int main() {
  std::jmp_buf a, b;
  switch (setjmp(a)) {
  case 0:
    go(a, 0);
    return 1;
  case 1:
    break;
  default:
    return 2;
  }
  switch (setjmp(b)) {
  case 0:
    go(b, -42);
    return 3;
  case -42:
    return 42;
  default:
    return 4;
  }
}
