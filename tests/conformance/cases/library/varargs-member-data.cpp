/* cf-test
purpose = "Extract a pointer to a data member"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct R {
  int v;
};
using P = int R::*;
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  P p = va_arg(a, P);
  va_end(a);
  R r{42};
  return r.*p;
}
int main() { return f(1, &R::v); }
