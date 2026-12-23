/* cf-test
purpose = "A discarded va_arg still attempts to consume one argument"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-exhausted"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  va_arg(a, int); // cf-fail
  va_end(a);
  return 42;
}
int main() { return f(0); }
