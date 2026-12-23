/* cf-test
purpose = "Decay an ordinary literal to a pointer to const char"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  auto p = va_arg(a, const char *);
  va_end(a);
  return *p;
}
int main() { return f(1, "*"); }
