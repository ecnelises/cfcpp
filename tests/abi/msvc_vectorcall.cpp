// Swap the two compilers across this boundary. The caller must leave
// stack slots for the fifth and sixth positional floating-point arguments.
using Callback = double(__vectorcall *)(int, double, float, int, double, float,
                                        int);
extern "C" int __vectorcall answer();
extern "C" double __vectorcall weighted(int, double, float, int, double, float,
                                        int);
extern "C" float __vectorcall series(float, float, float, float, float, float,
                                     float);
extern "C" int __vectorcall narrow(char, short, int &, float, int, float, int,
                                   double);
int __vectorcall difference(int, int);
double invoke(Callback);
Callback factory();

struct Calculator {
  int bias;
  int __vectorcall add(int, int, double, float, double, int) const;
  static int __vectorcall scale(int);
};
using Method = int (__vectorcall Calculator::*)(int, int, double, float, double,
                                                int) const;
int apply(Calculator const &, Method);

#ifdef PROVIDER
extern "C" int __vectorcall answer() { return 42; }
extern "C" double __vectorcall weighted(int a, double b, float c, int d,
                                        double e, float f, int g) {
  return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g;
}
extern "C" float __vectorcall series(float a, float b, float c, float d,
                                     float e, float f, float g) {
  return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g;
}
extern "C" int __vectorcall narrow(char a, short b, int &c, float d, int e,
                                   float f, int g, double h) {
  c += a + b;
  return c + int(d) + e + int(f) + g + int(h);
}
int __vectorcall difference(int a, int b) { return a - b; }
double invoke(Callback f) { return f(1, 2, 3, 4, 5, 6, 7); }
Callback factory() { return &weighted; }
int Calculator::add(int a, int b, double c, float d, double e, int f) const {
  return bias + a + 2 * b + 3 * int(c) + 4 * int(d) + 5 * int(e) + 6 * f;
}
int Calculator::scale(int x) { return x * 2; }
int apply(Calculator const &object, Method f) {
  return (object.*f)(1, 2, 3, 4, 5, 6);
}
#else
double __vectorcall callback(int a, double b, float c, int d, double e, float f,
                             int g) {
  return g + 2 * f + 3 * e + 4 * d + 5 * c + 6 * b + 7 * a;
}

int main() {
  if (answer() != 42 || difference(48, 6) != 42)
    return 1;
  if (weighted(1, 2, 3, 4, 5, 6, 7) != 140)
    return 2;
  if (series(7, 6, 5, 4, 3, 2, 1) != 84)
    return 3;
  int n = 3;
  if (narrow(1, -2, n, 4, 5, 6, 7, 8) != 32 || n != 2)
    return 4;
  if (invoke(&callback) != 84 || factory()(1, 2, 3, 4, 5, 6, 7) != 140)
    return 5;
  Calculator calc{9};
  if (calc.add(1, 2, 3, 4, 5, 6) != 100 || Calculator::scale(21) != 42)
    return 6;
  if (apply(calc, &Calculator::add) != 100)
    return 7;
  return 42;
}
#endif
