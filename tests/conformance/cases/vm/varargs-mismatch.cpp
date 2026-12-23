/* cf-test
purpose = "Do not read a floating argument as an integer"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-type"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  int x = va_arg(a, int); // cf-fail
  va_end(a);
  return x;
}
int main() { return f(1, 42.0); }
