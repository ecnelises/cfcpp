/* cf-test
purpose = "A constexpr object image contains each packed value."
clauses = ["class.bit","expr.const"]
mode = "run"
result = 42
*/
struct Bits {
  int n : 6;
  unsigned m : 5;
};
constexpr Bits b{20, 22};
static_assert(b.n + b.m == 42);
int main() { return b.n + b.m; }
