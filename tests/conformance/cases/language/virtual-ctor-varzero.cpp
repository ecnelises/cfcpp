/* cf-test
purpose = "Allow an empty variadic argument list in both constructor roles."
clauses = ["class.mi", "class.base.init", "expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct Base {
  int x;
};
struct Arm : virtual Base {
  int value;
  Arm(int n, ...) : Base{17}, value(x) {
    std::va_list a;
    va_start(a, n);
    while (n-- > 0)
      value += va_arg(a, int);
    va_end(a);
  }
};
struct Top : Arm {
  Top() : Base{25}, Arm(0) {}
};
int main() {
  Arm direct(0);
  Top t;
  return direct.value + t.value;
}
