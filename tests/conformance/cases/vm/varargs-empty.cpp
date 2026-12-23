/* cf-test
purpose = "Fail when reading the empty unnamed argument list"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-exhausted"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  return va_arg(a, int); // cf-fail
}
int main() { return f(0); }
