/* cf-test
purpose = "Copy a partially consumed variadic argument list in a secondary override."
clauses = ["class.virtual", "expr.call", "cstdarg.syn"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct A {
  virtual int sum(int, ...) = 0;
  int a = 1;
};
struct B {
  virtual int sum(int, ...) = 0;
  int b = 3;
};
struct D : A, B {
  int sum(int n, ...) override {
    std::va_list ap, cp;
    va_start(ap, n);
    int v = va_arg(ap, int);
    va_copy(cp, ap);
    for (int i = 1; i < n; ++i) {
      v += va_arg(ap, int);
      v += va_arg(cp, int);
    }
    va_end(cp);
    va_end(ap);
    return a + b + v;
  }
};
int use(B *b) { return b->sum(5, 2, 3, 4, 5, 6); }
int main() {
  D d;
  return use(&d);
}
