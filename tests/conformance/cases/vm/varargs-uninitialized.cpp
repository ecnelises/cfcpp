/* cf-test
purpose = "Require initialization of a va_list before use"
clauses = ["cstdarg.syn","expr.call"]
mode = "vm-ub"
code = "E.vm.ub.va-list"
*/
#include <cstdarg>
int main() {
  std::va_list a;
  return va_arg(a, int); // cf-fail
}
