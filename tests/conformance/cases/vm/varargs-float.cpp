/* cf-test
purpose = "Require double after default floating promotion"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-type"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  float x = va_arg(a, float); // cf-fail
  va_end(a);
  return int(x);
}
int main() { return f(1, 42.f); }
