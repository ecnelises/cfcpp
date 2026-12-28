/* cf-test
purpose = "Consume integer and floating variadic arguments in both constructor roles."
clauses = ["class.mi", "class.base.init", "expr.call"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct Base {
  int x;
};
struct Arm : virtual Base {
  int y;
  Arm(double z, ...) : Base{2} {
    std::va_list a;
    va_start(a, z);
    int n = va_arg(a, int);
    double d = va_arg(a, double);
    int m = va_arg(a, int);
    va_end(a);
    y = x + int(z) + n + int(d) + m;
  }
};
struct Top : Arm {
  int pad[3]{};
  Top() : Base{20}, Arm(4., 5, 1., 2) {}
};
int main() {
  Arm a(1., 2, 3., 2);
  Top b;
  if (a.y != 10 || b.x != 20)
    return 1;
  return a.y + b.y;
}
