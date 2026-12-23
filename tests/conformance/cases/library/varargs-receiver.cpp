/* cf-test
purpose = "Account for the implicit receiver in the variadic boundary"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct R {
  int x;
  int f(int n, ...) {
    std::va_list a;
    va_start(a, n);
    int v = va_arg(a, int);
    va_end(a);
    return x + v;
  }
};
int main() {
  R r{40};
  return r.f(1, 2);
}
