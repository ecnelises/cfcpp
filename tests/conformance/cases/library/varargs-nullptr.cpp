/* cf-test
purpose = "Pass nullptr through an ellipsis as void pointer"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  auto p = va_arg(a, void *);
  va_end(a);
  return p ? 0 : 42;
}
int main() { return f(1, nullptr); }
