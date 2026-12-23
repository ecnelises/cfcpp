/* cf-test
purpose = "The destination of va_copy must not be active"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-list"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  va_copy(a, a); // cf-fail
  va_end(a);
  return 0;
}
int main() { return f(0); }
