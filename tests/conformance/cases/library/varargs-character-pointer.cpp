/* cf-test
purpose = "Allow the void pointer and character pointer exception in either direction"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  auto p = va_arg(a, char *);
  auto q = va_arg(a, void *);
  va_end(a);
  return *p + *static_cast<char *>(q);
}
int main() {
  char x = 21;
  return f(2, static_cast<void *>(&x), &x);
}
