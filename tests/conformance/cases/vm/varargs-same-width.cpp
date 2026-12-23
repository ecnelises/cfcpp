/* cf-test
purpose = "Distinguish long from long long even on an LP64 target"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-type"
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  auto x = va_arg(a, long); // cf-fail
  va_end(a);
  return x;
}
int main() { return f(1, 42LL); }
