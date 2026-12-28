/* cf-test
purpose = "Evaluate ordinary and converted member pointers to a virtual override during constant evaluation."
clauses = ["class.mi", "expr.const", "class.virtual", "conv.mem", "expr.mptr.oper"]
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
struct Outer : Side, Arm {
  int m = 11;
};
using F = int (Arm::*)(int) const;
using G = int (Outer::*)(int) const;
constexpr F f = &Arm::score;
constexpr G g = f;
constexpr int check(G invoke) {
  Outer o{};
  if ((o.*f)(5) != 42 || !invoke)
    return 1;
  return (o.*invoke)(5);
}
static_assert(check(g) == 42);
int main() { return check(f); }
