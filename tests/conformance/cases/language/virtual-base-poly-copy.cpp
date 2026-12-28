/* cf-test
purpose = "Establish dispatch after copying a complete object or slicing an arm, and retain it during base assignment."
clauses = ["class.mi", "class.virtual", "class.copy.ctor", "class.copy.assign"]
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
struct Final : Side, Arm {
  int bonus = 5;
  int score(int k) const override { return n + a + k + bonus; }
};
int via_root(const Root *p) { return p->score(5); }
int via_arm(const Arm *p) { return p->score(5); }
int qualified(const Arm *p) { return p->Arm::score(5); }
int main() {
  Final x;
  x.n = 10;
  x.a = 22;
  Final y = x;
  x.n = 17;
  x.a = 20;
  Arm z = y;
  if (via_arm(&y) != 42 || via_arm(&x) != 47 || via_root(&z) != 37)
    return 1;
  static_cast<Arm &>(x) = y;
  if (via_root(&x) != 42)
    return 2;
  y.n = 13;
  return via_root(&x);
}
