/* cf-test
purpose = "Use the shared virtual base for dynamic type queries, void pointer casts, sibling casts and reference casts."
clauses = ["class.mi", "expr.dynamic.cast", "expr.typeid"]
mode = "run"
result = 42
*/
#include <typeinfo>
struct Root {
  int n = 17;
  virtual int score(int k) const { return n + k; }
};
struct Arm : virtual Root {
  int a = 20;
  int score(int k) const override { return n + a + k; }
};
struct Side : virtual Root {
  int b = 7;
};
struct Final : Side, Arm {
  int x = 5;
};
struct Other : Arm {
  int m;
};
int examine(Arm *a, Side *s, Root *r, Final *f) {
  if (typeid(*a) != typeid(Final) || typeid(*r) != typeid(*s))
    return 1;
  if (dynamic_cast<void *>(a) != f || dynamic_cast<void *>(r) != f)
    return 2;
  if (dynamic_cast<Side *>(a) != s || dynamic_cast<Final *>(s) != f ||
      dynamic_cast<Arm *>(r) != a)
    return 3;
  if (dynamic_cast<Other *>(s))
    return 4;
  return dynamic_cast<Final &>(*r).x + a->a + r->n;
}
int main() {
  Final f;
  return examine(&f, &f, &f, &f);
}
