/* cf-test
purpose = "Preserve a named floating argument and a floating result across a variadic virtual call."
clauses = ["class.virtual", "expr.call", "cstdarg.syn"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct A {
  virtual double eval(double, ...) const = 0;
  double n = 8.5;
};
struct B {
  virtual double eval(double, ...) const = 0;
  double m = 1.25;
};
struct D : A, B {
  double eval(double first, ...) const override {
    std::va_list ap;
    va_start(ap, first);
    double f = va_arg(ap, double);
    double g = va_arg(ap, double);
    int t = va_arg(ap, int);
    va_end(ap);
    return first + n + m + f + g + t;
  }
};
double use(const B &v) { return v.eval(20.25, 1.5f, 2.5, 8); }
int main() {
  D d;
  return use(d) == 42.0 ? 42 : 1;
}
