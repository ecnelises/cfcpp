/* cf-test
purpose = "Restart the list after matching va_end and reread the first argument"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int f(int n, ...) {
  std::va_list a;
  int s = 0;
  for (int i = 0; i < n; ++i) {
    va_start(a, n);
    s += va_arg(a, int);
    va_end(a);
  }
  return s;
}
int main() { return f(2, 21); }
