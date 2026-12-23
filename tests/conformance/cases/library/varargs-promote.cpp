/* cf-test
purpose = "Apply the default promotions to bool, short, char and float"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  int r = va_arg(a, int);
  r += va_arg(a, int);
  r += va_arg(a, int);
  r += int(va_arg(a, double));
  va_end(a);
  return r;
}
int main() { return f(4, true, short(20), char(19), 2.5f); }
