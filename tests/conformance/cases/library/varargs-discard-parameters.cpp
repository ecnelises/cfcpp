/* cf-test
purpose = "Do not evaluate discarded va_start parameters"
clauses = ["cstdarg.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  va_start(a, ++n, 42);
  int r = va_arg(a, int);
  va_end(a);
  return n + r;
}
int main() { return f(40, 2); }
