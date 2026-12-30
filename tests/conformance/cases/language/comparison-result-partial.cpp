/* cf-test
purpose = "A defaulted operator combines integral and floating-point comparisons."
clauses = ["class.spaceship", "expr.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
struct Pair {
  int x;
  double y;
  auto operator<=>(const Pair &) const = default;
};
static_assert(Pair{0, 3.5} < Pair{0, 4.});
int main() { return Pair{1, 0.} > Pair{0, 3.5} ? 42 : 1; }
