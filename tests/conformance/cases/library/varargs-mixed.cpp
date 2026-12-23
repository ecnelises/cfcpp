/* cf-test
purpose = "Interleave integer, double, wide integer and pointer arguments"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  int r = va_arg(a, int);
  r += int(va_arg(a, double));
  r += int(va_arg(a, long long));
  r += *va_arg(a, int *);
  va_end(a);
  return r;
}
int main() {
  int k = 20;
  return f(4, char(8), 10.5f, 4LL, &k);
}
