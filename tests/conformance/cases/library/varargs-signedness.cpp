/* cf-test
purpose = "Read corresponding signed and unsigned types for jointly representable values"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  unsigned r = va_arg(a, unsigned);
  r += va_arg(a, int);
  va_end(a);
  return r;
}
int main() { return f(2, 20, 22U); }
