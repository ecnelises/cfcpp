/* cf-test
purpose = "A local reference extends the lifetime of the comparison result."
clauses = ["expr.spaceship", "class.temporary"]
mode = "run"
result = 42
*/
#include <compare>
constexpr auto test(int a, int b) {
  const auto &ordering = a <=> b;
  return ordering < 0 ? 42 : 1;
}
static_assert(test(0, 1) == 42);
int main() { return test(3, 4); }
