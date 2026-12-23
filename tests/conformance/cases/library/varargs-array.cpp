/* cf-test
purpose = "Decay an array argument and preserve the pointee bounds"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  int *p = va_arg(a, int *);
  va_end(a);
  return p[0] + p[1];
}
int main() {
  int a[] = {20, 22};
  return f(1, a);
}
