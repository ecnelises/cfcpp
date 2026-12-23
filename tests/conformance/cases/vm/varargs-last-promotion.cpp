/* cf-test
purpose = "Before C++26 the last named parameter must agree with its promoted type"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
[cxx20]
code = "E.vm.ub.va-start"
[cxx23]
code = "E.vm.ub.va-start"
[cxx26]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(short n, ...) {
  std::va_list a;
  va_start(a, n); // cf-fail
  va_end(a);
  return n;
}
int main() { return f(42, 0); }
