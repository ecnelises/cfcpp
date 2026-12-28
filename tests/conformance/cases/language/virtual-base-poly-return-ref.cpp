/* cf-test
purpose = "Adjust a covariant reference return to the shared root or the intermediate class according to the call site."
clauses = ["class.mi", "class.virtual", "dcl.init.ref"]
mode = "run"
result = 42
*/
struct Root {
  int n = 16;
  virtual Root &get() { return *this; }
};
struct Arm : virtual Root {
  int m = 20;
  Arm &get() override { return *this; }
};
struct Outer : virtual Arm {
  int k = 6;
};
Root &through(Root &r) { return r.get(); }
Arm &through_arm(Arm &a) { return a.get(); }
int main() {
  Outer o;
  return &through(o) == static_cast<Root *>(&o) &&
                 &through_arm(o) == static_cast<Arm *>(&o)
             ? through(o).n + through_arm(o).m + o.k
             : 1;
}
