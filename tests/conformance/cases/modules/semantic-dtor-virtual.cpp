/* cf-test
purpose = "Dispatch to the final overrider through a type parameter bound to a base."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_virtual.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_virtual;
int n;
struct A {
  virtual ~A() { n += 40; }
};
struct B : A {
  ~B() override { n += 2; }
};
union Slot {
  B v;
  Slot() : v() {}
  ~Slot() {}
};
int main() {
  Slot s;
  A *p = &s.v;
  end(p);
  return n;
}
