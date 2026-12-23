/* cf-test
purpose = "Resume a live list after nested variadic invocations"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  int r = va_arg(a, int);
  if (n > 1)
    r += f(n - 1, 9, 1);
  r += va_arg(a, int);
  va_end(a);
  return r;
}
int main() { return f(4, 10, 2); }
