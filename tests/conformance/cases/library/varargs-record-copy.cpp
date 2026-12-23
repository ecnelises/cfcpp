/* cf-test
purpose = "Keep a copy of the cursor independent when reading record values"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct R {
  int x;
};
int f(int n, ...) {
  std::va_list a, b;
  va_start(a, n);
  va_copy(b, a);
  R r = va_arg(a, R);
  r.x += 2;
  va_end(a);
  int q = va_arg(b, R).x;
  va_end(b);
  return r.x + q;
}
int main() {
  R a{20};
  int y = f(1, a);
  return a.x == 20 ? y : 0;
}
