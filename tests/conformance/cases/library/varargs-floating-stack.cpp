/* cf-test
purpose = "Cross the floating register limit into stack arguments"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  double s = 0;
  for (int i = 0; i < n; ++i)
    s += va_arg(a, double);
  va_end(a);
  return int(s);
}
int main() { return f(10, 1., 2., 3., 4., 5., 6., 7., 8., 9., -3.); }
