/* cf-test
purpose = "A new virtual method in an arm can share an object with methods inherited through a virtual base."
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
struct Extra : Arm {
  virtual int value() const { return score(5); }
};
struct Final : Side, Extra {
  int mod = 5;
  int score(int k) const override { return n + a + k + mod; }
};
int use(const Extra *p) { return p->value(); }
int via_root(const Root *p) { return p->score(5); }
int via_arm(const Arm *p) { return p->score(5); }
int qualified(const Arm *p) { return p->Arm::score(5); }
int main() {
  Extra x;
  Final y;
  if (use(&x) != 42 || use(&y) != 47 || via_root(&y) != 47)
    return 1;
  return qualified(&y);
}
