/* cf-test
purpose = "Require one matching va_end for each invocation of va_start"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-list"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  va_end(a);
  va_end(a); // cf-fail
  return 42;
}
int main() { return f(0); }
