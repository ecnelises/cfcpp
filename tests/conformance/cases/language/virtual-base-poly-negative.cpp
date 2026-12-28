/* cf-test
purpose = "Call an overriding arm even when its shared polymorphic base precedes both arms."
clauses = ["class.mi", "class.virtual", "class.base.init"]
mode = "run"
result = 42
*/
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
struct Outer : virtual Arm, virtual Side {
  int z = 13;
};
struct More : Outer {
  int value = 21;
  int score(int k) const override { return value + z + k; }
};
int via_root(const Root *p) { return p->score(5); }
int via_arm(const Arm *p) { return p->score(5); }
int qualified(const Arm *p) { return p->Arm::score(5); }
int main() {
  Outer o;
  More d;
  if (via_root(&o) != 42 || via_arm(&o) != 42 || qualified(&o) != 42)
    return 1;
  if (via_root(&d) != 39 || via_arm(&d) != 39 || qualified(&d) != 42)
    return 2;
  return via_root(&o);
}
