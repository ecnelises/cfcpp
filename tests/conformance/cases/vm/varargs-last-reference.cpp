/* cf-test
purpose = "Before C++26 the last named parameter cannot have reference type"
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
int f(int &n, ...) {
  std::va_list a;
  va_start(a, n); // cf-fail
  va_end(a);
  return n;
}
int main() {
  int n = 42;
  return f(n, 0);
}
