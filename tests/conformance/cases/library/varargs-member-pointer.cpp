/* cf-test
purpose = "Promote arguments through a variadic member function pointer"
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
  auto p = &R::f;
  return (r.*p)(1, short(2));
}
