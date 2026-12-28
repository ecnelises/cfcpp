/* cf-test
purpose = "Dispatch through a shared base in an array during constant evaluation."
clauses = ["class.mi", "expr.const", "class.virtual"]
years = [26]
mode = "run"
result = 42
*/
struct Root {
  int n = 17;
  virtual constexpr int score(int k) const { return n + k; }
};
struct Arm : virtual Root {
  int a = 20;
  constexpr int score(int k) const override { return n + a + k; }
};
struct Side : virtual Root {
  int b = 7;
};
struct Holder : virtual Arm, virtual Side {
  int last = 9;
};
constexpr int from_arm(const Arm &a) { return a.score(5); }
constexpr int from_root(const Root *p) { return p->score(5); }
constexpr int test() {
  Holder v[2]{};
  Arm *p = &v[1];
  if (from_arm(*p) != 42 || from_root(p) != 42)
    return 1;
  v[1].n = 13;
  if (from_arm(v[1]) != 38)
    return 2;
  return from_root(&v[0]);
}
static_assert(test() == 42);
int main() { return test(); }
