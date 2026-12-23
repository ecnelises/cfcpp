/* cf-test
purpose = "Call a pointer to a member function retrieved from a list"
clauses = ["cstdarg.syn","expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct R {
  int get() { return 42; }
};
using P = int (R::*)();
int f(int n, ...) {
  std::va_list a;
  va_start(a, n);
  P p = va_arg(a, P);
  va_end(a);
  R r;
  return (r.*p)();
}
int main() { return f(1, &R::get); }
