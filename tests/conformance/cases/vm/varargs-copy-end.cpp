/* cf-test
purpose = "Require a separate va_end for the copy of a list"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-list"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a, b;
  va_start(a, n);
  va_copy(b, a);
  va_end(a);
  return 42; // cf-fail
}
int main() { return f(1, 42); }
