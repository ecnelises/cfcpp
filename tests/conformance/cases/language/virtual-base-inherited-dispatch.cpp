/* cf-test
purpose = "Cross-cast through polymorphic arms and locate the non-polymorphic shared root by RTTI."
clauses = ["class.mi", "expr.dynamic.cast", "class.virtual"]
mode = "run"
result = 42
*/
struct Root {
  int n;
};
struct A : virtual Root {
  virtual int f() const = 0;
};
struct B : virtual Root {
  virtual int g() const { return n; }
};
struct D : A, B {
  int x;
  int f() const override { return n + x; }
};
int main() {
  D d;
  A *a = &d;
  B *b = dynamic_cast<B *>(a);
  if (!b || dynamic_cast<A *>(b) != a || dynamic_cast<void *>(b) != &d)
    return 1;
  b->n = 39;
  d.x = 3;
  Root *p = dynamic_cast<Root *>(a);
  if (p != static_cast<Root *>(b) || b->g() != 39)
    return 2;
  return a->f();
}
