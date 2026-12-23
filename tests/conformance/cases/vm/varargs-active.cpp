/* cf-test
purpose = "Do not reinitialize an active list with va_start"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-list"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  va_start(a, n); // cf-fail
  va_end(a);
  return 42;
}
int main() { return f(1, 42); }
