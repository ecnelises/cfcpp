/* cf-test
purpose = "Promote floating arguments and extract them as double"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
int sum(int n, ...) {
  std::va_list ap;
  va_start(ap, n);
  double s = 0;
  for (int i = 0; i < n; ++i)
    s += va_arg(ap, double);
  va_end(ap);
  return int(s);
}
int main() { return sum(3, 20.25f, 21.25, 0.5f); }
