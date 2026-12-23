/* cf-test
purpose = "Fail when reading past the final unnamed argument"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-exhausted"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  int v = va_arg(a, int);
  return va_arg(a, int); // cf-fail
}
int main() { return f(1, 42); }
