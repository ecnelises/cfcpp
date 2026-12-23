/* cf-test
purpose = "Copy the partly consumed list and advance each cursor independently"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int x, ...) {
  std::va_list a, b;
  va_start(a, x);
  int v = va_arg(a, int);
  va_copy(b, a);
  v += va_arg(a, int);
  v += va_arg(a, int);
  v += va_arg(b, int);
  va_end(a);
  va_end(b);
  return v;
}
int main() { return f(1, 20, 10, 2); }
