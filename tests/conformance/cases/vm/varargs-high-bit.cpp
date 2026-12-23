/* cf-test
purpose = "Reject an unsigned argument outside the requested signed range"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-type"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  auto v = va_arg(a, int); // cf-fail
  va_end(a);
  return v;
}
int main() { return f(1, 0x80000000u); }
