/* cf-test
purpose = "Follow named integer stack arguments with both kinds of unnamed arguments"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
      int n, ...) {
  std::va_list a;
  va_start(a, n);
  int r = va_arg(a, int);
  r += int(va_arg(a, double));
  r += va_arg(a, int);
  va_end(a);
  return a0 + a8 + n + r;
}
int main() { return f(1, 0, 0, 0, 0, 0, 0, 0, 2, 3, 4, 10., 22); }
