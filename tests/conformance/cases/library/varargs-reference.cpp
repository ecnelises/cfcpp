/* cf-test
purpose = "Preserve updates to a cursor passed by reference"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int v(std::va_list &args) { return va_arg(args, int); }
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  int r = v(a);
  r += v(a);
  va_end(a);
  return r;
}
int main() { return f(2, 20, 22); }
