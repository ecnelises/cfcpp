/* cf-test
purpose = "Reject a negative int read as unsigned int"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-type"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  auto v = va_arg(a, unsigned); // cf-fail
  va_end(a);
  return v;
}
int main() { return f(1, -1); }
