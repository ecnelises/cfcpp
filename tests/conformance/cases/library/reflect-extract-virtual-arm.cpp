/* cf-test
purpose = "Extract an overriding member and follow its virtual base path after an ordinary member pointer conversion."
clauses = ["class.mi", "expr.const", "class.virtual", "conv.mem", "meta.reflection.extract"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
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
constexpr F f = std::meta::extract<F>(^^Arm::score);
constexpr G g = f;
constexpr int check(G invoke) {
  Outer o{};
  if ((o.*f)(5) != 42 || !invoke)
    return 1;
  return (o.*invoke)(5);
}
static_assert(check(g) == 42);
int main() { return check(f); }
