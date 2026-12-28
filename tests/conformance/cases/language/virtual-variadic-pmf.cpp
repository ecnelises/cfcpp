/* cf-test
purpose = "Dispatch through a variadic pointer to member of a secondary base."
clauses = ["class.virtual", "expr.call", "cstdarg.syn", "expr.mptr.oper"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct A {
  virtual int get(int, ...) const = 0;
  int x = 12;
};
struct B {
  virtual int get(int, ...) const = 0;
  int y = 5;
};
struct Both : A, B {
  int get(int n, ...) const override {
    std::va_list ap;
    va_start(ap, n);
    auto q = va_arg(ap, const int *);
    auto v = va_arg(ap, long long);
    auto w = va_arg(ap, double);
    va_end(ap);
    return x + y + n + *q + (v == 0x123456789LL ? int(w) : 0);
  }
};
int call(const B *b, int (B::*fn)(int, ...) const) {
  const int n = 11;
  return (b->*fn)(4, &n, 0x123456789LL, 10.0);
}
int main() {
  Both v;
  return call(&v, &B::get);
}
