/* cf-test
purpose = "Do not access a list after its matching va_end"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-list"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  va_end(a);
  return va_arg(a, int); // cf-fail
}
int main() { return f(1, 42); }
