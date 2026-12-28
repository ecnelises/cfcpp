/* cf-test
purpose = "Use a shared root for virtual dispatch while a qualified call addresses the declaring arm."
clauses = ["class.mi", "class.virtual", "class.member.lookup"]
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
struct Derived : Side, Arm {
  int d = 21;
};
struct Final : Derived {
  int score(int k) const override { return d + b + k; }
};
int via_root(const Root *p) { return p->score(5); }
int via_arm(const Arm *p) { return p->score(5); }
int qualified(const Arm *p) { return p->Arm::score(5); }
int main() {
  Derived d[2];
  Final f;
  if (via_root(&d[1]) != 42 || via_arm(&d[1]) != 42 || qualified(&d[1]) != 42)
    return 1;
  if (via_root(&f) != 33 || via_arm(&f) != 33 || qualified(&f) != 42)
    return 2;
  d[0].a = 15;
  d[0].n = 22;
  return via_arm(&d[0]);
}
