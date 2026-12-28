// Each caller only sees the base. The provider owns the dynamic type and
// its tables. The same method implements three slots at different offsets.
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
  virtual int sum(int n, ...) const = 0;
};
struct Right {
  int y = 5;
  virtual int sum(int n, ...) const = 0;
  virtual Result read(int n, ...) const = 0;
};
struct Third {
  int z = 7;
  virtual Result read(int n, ...) const = 0;
  virtual int sum(int n, ...) const = 0;
};
extern "C" API void acquire(Left **, Right **, Third **);
#ifdef PROVIDER
struct All : Left, Right, Third {
  int value = 11;
  int sum(int n, ...) const override;
  Result read(int n, ...) const override;
};
int All::sum(int n, ...) const {
  std::va_list args;
  va_start(args, n);
  int total = x + y + z + value;
  for (int i = 0; i < n; ++i) {
    total += int(va_arg(args, double));
    total += va_arg(args, int);
  }
  va_end(args);
  return total;
}
Result All::read(int n, ...) const {
  std::va_list args;
  va_start(args, n);
  auto p = va_arg(args, const int *);
  auto a = va_arg(args, long long);
  auto b = va_arg(args, double);
  auto c = va_arg(args, int);
  va_end(args);
  return {a == 0x123456789LL ? y + n : -1, int(b) + *p + z, c + value};
}
All objects[2];
extern "C" API void acquire(Left **l, Right **r, Third **t) {
  *l = objects + 1;
  *r = objects + 1;
  *t = objects + 1;
}
#else
int main() {
  Left *l;
  Right *r;
  Third *t;
  acquire(&l, &r, &t);
  const int *p = &l->x;
  if (l->sum(0) != 26)
    return 1;
  if (r->sum(3, 1.5, 2, 3.5f, 4, -1.5, 3) != 38)
    return 2;
  if (t->sum(3, 1.5, 2, 3.5f, 4, -1.5, 3) != 38)
    return 3;
  auto a = r->read(2, p, 0x123456789LL, 2.5, 12);
  if (a.a != 7 || a.b != 12 || a.c != 23)
    return 4;
  auto b = t->read(2, p, 0x123456789LL, 2.5, 12);
  if (b.a != 7 || b.b != 12 || b.c != 23)
    return 5;
  auto call = &Third::sum;
  if ((t->*call)(1, 8.0, 8) != 42)
    return 6;
  return b.a + b.b + b.c;
}
#endif
