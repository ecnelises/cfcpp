/* cf-test
purpose = "Instantiate va_arg with the deduced type in a function template"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
template <class T> T f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  T v = va_arg(a, T);
  va_end(a);
  return v;
}
int main() { return f<int>(1, 20) + int(f<double>(1, 22.)); }
