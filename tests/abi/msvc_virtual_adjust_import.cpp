// A client-owned table needs both a direct import and a receiver-adjusting
// jump to the same imported variadic body.
#include <cstdarg>
#ifdef DLL_TEST
#ifdef PROVIDER
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
#else
#define API
#endif
struct A {
  virtual double eval(double, ...) const = 0;
  double x = 2.5;
};
struct B {
  virtual double eval(double, ...) const = 0;
  double y = 5.5;
};
struct C {
  virtual double eval(double, ...) const = 0;
  double z = 10.5;
};
struct T : A, B, C {
  API double eval(double, ...) const override;
};
#ifdef PROVIDER
double T::eval(double first, ...) const {
  std::va_list args;
  va_start(args, first);
  auto a = va_arg(args, double);
  auto b = va_arg(args, int);
  auto c = va_arg(args, double);
  auto d = va_arg(args, long long);
  va_end(args);
  return d == 0x123456789LL ? x + y + z + first + a + b + c : -1.0;
}
#else
double left(const A *p) { return p->eval(2.5, 4.5, 6, 10.5, 0x123456789LL); }
double middle(const B *p) { return p->eval(2.5, 4.5, 6, 10.5, 0x123456789LL); }
double right(const C *p) { return p->eval(2.5, 4.5, 6, 10.5, 0x123456789LL); }
int main() {
  T t;
  return left(&t) == 42.0 && middle(&t) == 42.0 && right(&t) == 42.0 ? 42 : 1;
}
#endif
