/* cf-test
purpose = "Require va_end before the function initializing the arguments returns"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-list"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  return va_arg(a, int); // cf-fail
}
int main() { return f(1, 42); }
