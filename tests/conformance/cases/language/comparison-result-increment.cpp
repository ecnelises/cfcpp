/* cf-test
purpose = "Both postfix increment operands are evaluated once."
clauses = ["expr.spaceship", "expr.post.incr"]
mode = "run"
result = 42
*/
#include <compare>
static_assert((1 <=> 1) == std::strong_ordering::equal);
static_assert((22 <=> 20) > 0);
int main() {
  int i = 0, j = 1;
  auto a = i++ <=> j++;
  return a < 0 && i == 1 && j == 2 ? 42 : 1;
}
