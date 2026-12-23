/* cf-test
purpose = "Do not copy an already ended list"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-list"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a, b;
  va_start(a, n);
  va_end(a);
  va_copy(b, a); // cf-fail
  va_end(b);
  return 0;
}
int main() { return f(0); }
