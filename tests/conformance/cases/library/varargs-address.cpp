/* cf-test
purpose = "Support a last named parameter with a deleted address-of operator"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct S {
  S *operator&() = delete;
};
int f(S s, ...) {
  std::va_list a;
  va_start(a, s);
  int r = va_arg(a, int);
  va_end(a);
  return r;
}
int main() { return f(S{}, 42); }
