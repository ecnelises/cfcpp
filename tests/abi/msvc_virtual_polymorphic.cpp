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

struct Root {
  int n = 17;
  virtual int score(int k) const { return n + k; }
  virtual Root *self(bool b) { return b ? this : nullptr; }
};
struct Arm : virtual Root {
  int a = 20;
  Arm() {}
  int score(int k) const override { return n + a + k; }
  Arm *self(bool b) override { return b ? this : nullptr; }
};
struct Side : virtual Root {
  int tag = 6;
};
struct Both : Side, Arm {
  int extra = 5;
  int score(int k) const override { return n + a + k + extra - tag; }
  Both *self(bool b) override { return b ? this : nullptr; }
};
struct Outer : virtual Arm {
  int mark = 8;
};
struct Introduced : virtual Root {
  int b = 25;
  virtual int read() { return n + b; }
};
struct Other {
  int v = 7;
  virtual int read() { return v; }
};
struct Pair : Root, Other {};
struct Nested : virtual Pair {
  int x = 18;
  int read() override { return v + x + n; }
};
struct Sample : virtual Nested {
  int mark = 12;
};
struct Observed {
  Arm *arm;
  Root *from_arm;
  Both *both;
  Arm *right;
  Side *left;
  Root *shared;
  Outer *outer;
  Arm *earlier;
  Root *header;
  Introduced *middle;
  Root *tail;
  Sample *sample;
  Nested *nested;
  Other *secondary;
  unsigned sizes[6];
};
using Check = int (*)(Observed *);
extern "C" API int inspect_polymorphic(Check);
#ifdef PROVIDER
extern "C" API int inspect_polymorphic(Check check) {
  Arm a[2];
  Both both[2];
  Outer o[2];
  Introduced i;
  Sample s;
  Observed h{a,
             a,
             both,
             both,
             both,
             both,
             o,
             o,
             o,
             &i,
             &i,
             &s,
             &s,
             &s,
             {sizeof(Arm), sizeof(Both), sizeof(Outer), sizeof(Introduced),
              sizeof(Sample), sizeof(Nested)}};
  int n = check(&h);
  if (n != 42)
    return n;
  if (a[1].a != 14 || both[1].tag != 10 || both[1].extra != 6 || o[1].n != 22)
    return 13;
  if (i.b != 5 || s.x != 11)
    return 14;
  return 42;
}
#else
int from_arm(Arm *a, int k) { return a->score(k); }
int from_root(Root *r, int k) { return r->score(k); }
Arm *arm_self(Arm *a, bool b) { return a->self(b); }
Root *root_self(Root *r, bool b) { return r->self(b); }
Both *both_self(Both *both, bool b) { return both->self(b); }
int inspect(Observed *p) {
  auto &h = *p;
  unsigned sizes[] = {sizeof(Arm),        sizeof(Both),   sizeof(Outer),
                      sizeof(Introduced), sizeof(Sample), sizeof(Nested)};
  for (int i = 0; i < 6; ++i)
    if (h.sizes[i] != sizes[i])
      return 1;
  if (static_cast<Root *>(h.arm) != h.from_arm || from_arm(h.arm, 5) != 42 ||
      from_root(h.from_arm, 5) != 42)
    return 2;
  if (static_cast<Arm *>(h.both) != h.right ||
      static_cast<Side *>(h.both) != h.left ||
      static_cast<Root *>(h.left) != h.shared ||
      static_cast<Root *>(h.right) != h.shared)
    return 3;
  if (from_arm(h.right, 6) != 42 || from_root(h.shared, 6) != 42 ||
      h.left->score(6) != 42)
    return 4;
  if (root_self(h.shared, true) != h.shared ||
      arm_self(h.right, true) != h.right || both_self(h.both, true) != h.both)
    return 5;
  if (root_self(h.shared, false) || arm_self(h.right, false) ||
      both_self(h.both, false))
    return 6;
  if (static_cast<Arm *>(h.outer) != h.earlier ||
      static_cast<Root *>(h.earlier) != h.header ||
      from_arm(h.earlier, 5) != 42 || from_root(h.header, 5) != 42)
    return 7;
  if (arm_self(h.earlier, true) != h.earlier ||
      root_self(h.header, true) != h.header)
    return 8;
  if (h.middle->read() != 42 || static_cast<Root *>(h.middle) != h.tail ||
      from_root(h.tail, 25) != 42)
    return 9;
  if (static_cast<Nested *>(h.sample) != h.nested ||
      static_cast<Other *>(h.nested) != h.secondary)
    return 10;
  if (h.nested->read() != 42 || h.secondary->read() != 42)
    return 11;
  h.arm[1].a = 14;
  h.both[1].tag = 10;
  h.both[1].extra = 6;
  h.outer[1].n = 22;
  h.middle->b = 5;
  h.sample->x = 11;
  if (from_arm(h.arm + 1, 11) != 42 || from_arm(h.both + 1, 9) != 42 ||
      from_arm(h.outer + 1, 0) != 42)
    return 12;
  return 42;
}
int main() { return inspect_polymorphic(inspect); }
#endif
