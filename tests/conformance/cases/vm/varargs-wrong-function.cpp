/* cf-test
purpose = "Require va_end within the invocation that started the list"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-list"
*/
#include <cstdarg>
void done(std::va_list &a) { va_end(a); } // cf-fail
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  done(a);
  return 0;
}
int main() { return f(1, 42); }
