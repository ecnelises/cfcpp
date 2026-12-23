/* cf-test
purpose = "Expose va_list and macros through the compatibility header"
clauses = ["cstdarg.syn","headers"]
mode = "run"
result = 42
*/
#include <stdarg.h>
int f(int n, ...) {
  va_list a;
  va_start(a, n);
  int r = va_arg(a, int);
  va_end(a);
  return r;
}
int main() { return f(1, 42); }
