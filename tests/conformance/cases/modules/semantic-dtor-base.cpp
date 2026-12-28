/* cf-test
purpose = "Select a virtual base and suppress dynamic dispatch in an imported destructor call."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_base.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_base;
int n;
struct A {
  int v = 42;
  virtual ~A() { n = v; }
};
struct B : virtual A {
  ~B() override { v = 1; }
};
union Slot {
  B v;
  Slot() : v() {}
  ~Slot() {}
};
int main() {
  Slot s;
  A *p = &s.v;
  end(s.v, p);
  return n;
}
