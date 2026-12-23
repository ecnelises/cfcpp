/* cf-test
purpose = "Preserve ellipsis arguments when the destination subobject has an offset."
clauses = ["class.inhctor.init", "expr.call"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdarg>
struct Prefix {
  int n = 1;
};
struct Base {
  int n;
  Base(int x, ...) {
    std::va_list args;
    va_start(args, x);
    n = x + va_arg(args, int);
    va_end(args);
  }
};
struct Derived : Prefix, Base {
  using Base::Base;
};
int main() {
  Derived value(40, 2);
  Base &base = value;
  return base.n;
}
