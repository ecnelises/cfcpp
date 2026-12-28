// Provider defines every Arm constructor. The client uses the same entries
// for complete objects and for subobjects whose shared base has moved.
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

struct Shared {
  int *count;
  int value;
  Shared(int *p, int n) : count(p), value(n) { ++*p; }
  Shared(const Shared &s) : Shared(s.count, s.value + 10) {}
};
struct API Arm : virtual Shared {
  int code;
  Arm(int *p, int n);
  Arm(int *p, double n);
  Arm(int *p, int a, double b, int c, int d);
  Arm(int *p, ...);
  Arm(const Arm &);
  Arm(Arm &&);
};
#ifdef PROVIDER
Arm::Arm(int *p, int n) : Shared(p, n), code(value + n) {}
Arm::Arm(int *p, double n) : Arm(p, int(n) + 1) {}
Arm::Arm(int *p, int a, double b, int c, int d)
    : Shared(p, a + d), code(value + int(b) + c) {}
Arm::Arm(int *p, ...) : Shared(p, 13) {
  std::va_list list;
  va_start(list, p);
  int a = va_arg(list, int);
  double b = va_arg(list, double);
  int c = va_arg(list, int);
  va_end(list);
  code = value + a + int(b) + c;
}
Arm::Arm(const Arm &s) : Shared(s), code(s.code + value) {}
Arm::Arm(Arm &&s) : Shared(s.count, 18), code(s.code - value) { s.code = -1; }
#else
struct Side : virtual Shared {
  int right;
  Side(int *p) : Shared(p, 9), right(value) {}
};
struct Joined : Arm, Side {
  int pad[5]{};
  Joined(int *p) : Shared(p, 30), Arm(p, 4.0), Side(p) {}
  Joined(int *p, int a) : Shared(p, 12), Arm(p, a, 5.0, 7, 10), Side(p) {}
  Joined(int *p, double a) : Shared(p, 26), Arm(p, 1, a, 3), Side(p) {}
};
int main() {
  int n = 0;
  Arm a(&n, 4);
  if (n != 1 || a.value != 4 || a.code != 8)
    return 1;
  Arm b(&n, 5.0);
  if (n != 2 || b.value != 6 || b.code != 12)
    return 2;
  Arm wide(&n, 2, 3.0, 5, 7);
  if (n != 3 || wide.value != 9 || wide.code != 17)
    return 3;
  Arm tail(&n, 11, 13.0, 5);
  if (n != 4 || tail.value != 13 || tail.code != 42)
    return 4;
  Arm copy(a);
  if (n != 5 || copy.value != 14 || copy.code != 22)
    return 5;
  Arm move(static_cast<Arm &&>(copy));
  if (n != 6 || move.value != 18 || move.code != 4 || copy.code != -1)
    return 6;
  Joined first(&n);
  if (n != 7 || first.value != 30 || first.right != 30 || first.code != 35)
    return 7;
  Joined second(&n, 20);
  if (n != 8 || second.value != 12 || second.code != 24)
    return 8;
  Joined third(&n, 12.0);
  if (n != 9 || third.value != 26 || third.code != 42)
    return 9;
  Joined saved(first);
  if (n != 10 || saved.value != 40 || saved.code != 75)
    return 10;
  Joined moved(static_cast<Joined &&>(saved));
  if (n != 11 || moved.value != 50 || moved.code != 25 || saved.code != -1)
    return 11;
  return static_cast<Shared *>(static_cast<Arm *>(&moved)) ==
                 static_cast<Shared *>(static_cast<Side *>(&moved))
             ? 42
             : 12;
}
#endif
