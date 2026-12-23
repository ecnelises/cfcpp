/* cf-test
purpose = "Exhaust independent integer and floating-point register sequences"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(double x, int n, ...) {
  std::va_list a;
  va_start(a, n);
  int s = int(x);
  for (int i = 0; i < n; ++i) {
    s += va_arg(a, int);
    s -= int(va_arg(a, double));
  }
  va_end(a);
  return s;
}
int main() {
  return f(10.0, 10, 1, 1., 2, 2., 3, 3., 4, 4., 5, 5., 6, 6., 7, 7., 8, 8., 9,
           9., 42, 10.);
}
