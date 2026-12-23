/* cf-test
purpose = "Promote arguments in an indirect variadic call"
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
  va_end(a);
  return r;
}
int main() {
  auto p = &f;
  return p(2, short(20), 22.0f);
}
