/* cf-test
purpose = "Initialize and finish a list without any unnamed argument"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list ap;
  va_start(ap, n);
  va_end(ap);
  return n;
}
int main() { return f(42); }
