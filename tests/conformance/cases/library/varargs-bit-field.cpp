/* cf-test
purpose = "Promote a narrow unsigned bit-field to int by value range"
clauses = ["cstdarg.syn","expr.call","conv.prom"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct S {
  unsigned v : 7;
};
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  int r = va_arg(a, int);
  va_end(a);
  return r;
}
int main() {
  S s{42};
  return f(1, s.v);
}
