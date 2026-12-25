/* cf-test
purpose = "Support covariant pointer and reference return types across single, multiple, virtual, chained, cv-relaxed, constexpr, member-pointer, and throwing overrides."
clauses = ["class.virtual"]
mode = "run"
result = 42
*/
struct Base {
  int a = 10;
  virtual ~Base() = default;
};
struct Pad {
  int pad = 99;
};
struct Derived : Pad, Base {
  int b = 32;
};
struct Mid : Derived {
  int m = 1;
};
struct Leaf : Mid {
  int l = 2;
};
struct VBase {
  int va = 20;
  virtual ~VBase() = default;
};
struct VDerived : virtual VBase {
  int vb = 22;
};
struct Producer {
  virtual Base *make(bool want_null) const = 0;
  virtual Base &ref() const = 0;
  virtual const Base *cref() const = 0;
  virtual VBase *vmake() const = 0;
  virtual Base *maybe_throw(bool fail) const = 0;
  virtual ~Producer() = default;
};
struct MidProducer : Producer {
  Mid mid;
  VDerived vd;
  Mid *make(bool want_null) const override {
    return want_null ? nullptr : const_cast<Mid *>(&mid);
  }
  Mid &ref() const override { return const_cast<Mid &>(mid); }
  Derived *cref() const override { return const_cast<Mid *>(&mid); }
  VDerived *vmake() const override { return const_cast<VDerived *>(&vd); }
  Derived *maybe_throw(bool fail) const override {
    if (fail)
      throw 7;
    return const_cast<Mid *>(&mid);
  }
};
struct LeafProducer : MidProducer {
  Leaf leaf;
  Leaf *make(bool want_null) const override {
    return want_null ? nullptr : const_cast<Leaf *>(&leaf);
  }
};
struct CBase {
  int x = 12;
};
struct CPadded {
  int p = 55;
};
struct CDerived : CPadded, CBase {
  int y = 30;
};
struct CProducer {
  constexpr virtual const CBase *get() const = 0;
};
struct CDerivedProducer : CProducer {
  CDerived d{};
  constexpr const CDerived *get() const override { return &d; }
};
constexpr int test_constexpr() {
  CDerivedProducer cp;
  const CProducer &p = cp;
  const CBase *b = p.get();
  return b->x + 30;
}
static_assert(test_constexpr() == 42);
int main() {
  LeafProducer lp;
  Producer &p = lp;
  if (p.make(true) != nullptr)
    return 1;
  Base *b = p.make(false);
  if (b->a + static_cast<Derived *>(b)->b != 42)
    return 2;
  Base *via_mptr = (p.*&Producer::make)(false);
  if (via_mptr != b)
    return 3;
  Base &r = p.ref();
  if (r.a + static_cast<Derived &>(r).b != 42)
    return 4;
  const Base *cb = p.cref();
  if (cb->a != 10)
    return 5;
  VBase *vb = p.vmake();
  if (vb->va + dynamic_cast<VDerived *>(vb)->vb != 42)
    return 6;
  int caught = 0;
  try {
    (void)p.maybe_throw(true);
  } catch (int v) {
    caught = v;
  }
  if (caught != 7)
    return 7;
  if (p.maybe_throw(false)->a != 10)
    return 8;
  return test_constexpr();
}
