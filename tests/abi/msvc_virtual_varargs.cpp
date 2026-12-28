// In a client-emitted virtual table a variadic import must preserve all
// argument slots, including the home area and an indirect result pointer.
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

struct Result {
  int a, b, c;
};
struct Left {
  int x = 3;
  virtual API int sum(int n, ...) const;
};
struct Right {
  int y = 5;
  virtual API Result read(int n, ...) const;
};
#ifdef PROVIDER
int Left::sum(int n, ...) const {
  std::va_list args;
  va_start(args, n);
  int value = x;
  for (int i = 0; i < n; ++i) {
    value += int(va_arg(args, double));
    value += va_arg(args, int);
  }
  va_end(args);
  return value;
}
Result Right::read(int n, ...) const {
  std::va_list args;
  va_start(args, n);
  auto p = va_arg(args, const int *);
  auto a = va_arg(args, long long);
  auto b = va_arg(args, double);
  auto c = va_arg(args, int);
  va_end(args);
  return {a == 0x123456789LL ? y + n : -1, int(b) + *p, c};
}
#else
struct Both : Left, Right {
  int z = 17;
};
int invoke(const Left *p) { return p->sum(3, 1.5, 2, 3.5f, 4, -1.5, 3); }
Result read(const Right *p, const int *q) {
  return p->read(1, q, 0x123456789LL, 2.5, 11);
}
int main() {
  Both a[2];
  a[1].x = 4;
  a[1].y = 7;
  int n = invoke(a + 1);
  Result r = read(a + 1, &a[0].x);
  if (n != 16 || r.a != 8 || r.b != 5 || r.c != 11 || a[1].z != 17)
    return 1;
  return n + r.a + r.b + r.c + a[0].sum(0) - 1;
}
#endif
