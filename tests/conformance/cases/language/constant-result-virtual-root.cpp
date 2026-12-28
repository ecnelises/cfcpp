/* cf-test
purpose = "A stored pointer to a shared base adjusts back to its static complete object."
clauses = ["expr.const", "class.mi", "expr.dynamic.cast", "class.virtual"]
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
struct Derived : Side, Arm {
  int x = 10;
};
constexpr Arm x{};
constexpr const Root *r = &x;
static_assert(r->score(5) == 42 && dynamic_cast<const Arm *>(r) == &x);
int main() { return r->score(5); }
