/* cf-test
purpose = "Prefer a rewritten three-way comparison with better conversions."
clauses = ["over.match.oper", "over.match.best"]
mode = "run"
result = 42
hosted = true
*/
#include <compare>
struct Value {
  int n;
  constexpr bool operator<(long) const { return false; }
  constexpr auto operator<=>(int r) const { return n <=> r; }
};
static_assert(Value{1} < 2);
static_assert((2 <=> Value{1}) > 0);
int main() { return 2 > Value{1} && Value{1} <= 1 ? 42 : 1; }
