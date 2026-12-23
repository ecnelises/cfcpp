/* cf-test
purpose = "Consume a list passed as a helper parameter and finish it in the caller"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int v(int n, std::va_list args) {
  int s = 0;
  for (int i = 0; i < n; ++i)
    s += va_arg(args, int);
  return s;
}
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  int r = v(n, a);
  va_end(a);
  return r;
}
int main() { return f(2, 20, 22); }
