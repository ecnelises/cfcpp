/* cf-test
purpose = "Preserve the side effect of a discarded va_arg expression"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  va_arg(a, int);
  int r = va_arg(a, int);
  va_end(a);
  return r;
}
int main() { return f(2, 0, 42); }
