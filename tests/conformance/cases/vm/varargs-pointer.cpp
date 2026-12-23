/* cf-test
purpose = "Preserve the pointee type when checking pointer arguments"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-type"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  auto p = va_arg(a, double *); // cf-fail
  va_end(a);
  return 42;
}
int main() {
  int x = 42;
  return f(1, &x);
}
