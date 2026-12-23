/* cf-test
purpose = "Reject va_start in a required constant expression"
clauses = ["cstdarg.syn","expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <cstdarg>
constexpr int f(int n, ...) {
  if (n == 0)
    return 0;
  std::va_list a;
  va_start(a, n); // cf-fail
  int x = va_arg(a, int);
  va_end(a);
  return x;
}
static_assert(f(1, 42) == 42);
