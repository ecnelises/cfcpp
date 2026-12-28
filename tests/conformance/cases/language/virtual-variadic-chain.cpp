/* cf-test
purpose = "Use the final variadic override after two receiver adjustments and keep a qualified call direct."
clauses = ["class.virtual", "expr.call", "cstdarg.syn", "class.mi"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct A {
  virtual int sum(int, ...) const = 0;
  int x = 1;
};
struct B {
  virtual int sum(int, ...) const = 0;
  int y = 2;
};
struct Mid : A, B {
  int sum(int n, ...) const override { return x + y + n; }
};
struct C {
  virtual int sum(int, ...) const = 0;
  int z = 4;
};
struct Final : C, Mid {
  int sum(int n, ...) const override {
    std::va_list a;
    va_start(a, n);
    double d = va_arg(a, double);
    int i = va_arg(a, int);
    va_end(a);
    return x + y + z + n + int(d) + i;
  }
};
int call(B &b) { return b.sum(10, 5.5, 20); }
int main() {
  Final f;
  return f.Mid::sum(1) == 4 ? call(f) : 1;
}
