/* cf-test
purpose = "Account for a result object address when locating unnamed arguments"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct R {
  int x;
};
R f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  R v{va_arg(a, int)};
  va_end(a);
  return v;
}
int main() { return f(1, 42).x; }
