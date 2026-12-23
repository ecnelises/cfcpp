/* cf-test
purpose = "Read an aggregate argument by value from an ellipsis"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct S {
  int x;
  int y;
};
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  S s = va_arg(a, S);
  va_end(a);
  return s.x + s.y;
}
int main() { return f(1, S{20, 22}); }
