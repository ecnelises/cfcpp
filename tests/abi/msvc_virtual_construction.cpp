// Keep construction and destruction in the same image. Exercise both
// compilers' virtual base adjustments on storage supplied by the other.
#ifdef DLL_TEST
#ifdef PROVIDER
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
#else
#define API
#endif

#include <typeinfo>
// A callback observes an intermediate dynamic type. The provider alone
// constructs and destroys the objects. The two complete classes move
// the shared vfptrs in opposite directions relative to the active arm.
struct Root {
  int n = 17;
  virtual int first() const { return n; }
};
struct Other {
  int m = 20;
  virtual int second() const { return m; }
};
struct Both : Root, Other {};
struct Arm;
using Observe = int (*)(Arm *, Root *, Other *);
struct Arm : virtual Both {
  int a = 5;
  Observe check;
  int *out;
  Arm(Observe f, int *p) : check(f), out(p) { *out = f(this, this, this); }
  ~Arm() { out[1] = check(this, this, this); }
  int first() const override { return n + a; }
  int second() const override { return m + a; }
};
struct Further : Arm {
  int pad[6]{};
  Further(Observe f, int *p) : Arm(f, p) {}
  int first() const override { return -1; }
  int second() const override { return -2; }
};
struct Earlier : virtual Arm {
  int b = 10;
  Earlier(Observe f, int *p) : Arm(f, p) {}
  int first() const override { return -3; }
  int second() const override { return -4; }
};
extern "C" API int inspect_active(Observe);
#ifdef PROVIDER
extern "C" API int inspect_active(Observe check) {
  int data[6]{};
  {
    Arm a(check, data);
  }
  {
    Further f(check, data + 2);
  }
  {
    Earlier e(check, data + 4);
  }
  for (int i = 0; i != 6; ++i)
    if (data[i] != 42)
      return 10 * i + data[i] + 50;
  return 42;
}
#else
int verify(Arm *a, Root *p, Other *q) {
  if (dynamic_cast<void *>(p) != a)
    return 1;
  if (dynamic_cast<void *>(q) != a)
    return 2;
  if (typeid(*p) != typeid(Arm) || typeid(*q) != typeid(Arm))
    return 3;
  if (dynamic_cast<Arm *>(p) != a || dynamic_cast<Arm *>(q) != a)
    return 4;
  if (dynamic_cast<Other *>(p) != q || dynamic_cast<Root *>(q) != p)
    return 5;
  if (p->first() != 22 || q->second() != 25)
    return 6;
  return p->n + q->second();
}
int main() { return inspect_active(verify); }
#endif
