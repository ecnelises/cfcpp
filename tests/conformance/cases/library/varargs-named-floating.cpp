/* cf-test
purpose = "Read unnamed arguments after the fixed floating register bank fills"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(double a0, double a1, double a2, double a3, double a4, double a5,
      double a6, double a7, double a8, int n, ...) {
  std::va_list a;
  va_start(a, n);
  int r = va_arg(a, int);
  r += int(va_arg(a, double));
  va_end(a);
  return int(a0 + a8) + n + r;
}
int main() { return f(1., 0., 0., 0., 0., 0., 0., 0., 2., 3, 4, 32.); }
