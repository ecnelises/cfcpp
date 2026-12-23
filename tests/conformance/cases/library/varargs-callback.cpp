/* cf-test
purpose = "Decay a function designator before passing it through an ellipsis"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int add(int x) { return x + 1; }
using P = int (*)(int);
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  P p = va_arg(a, P);
  va_end(a);
  return p(41);
}
int main() { return f(1, add); }
