/* cf-test
purpose = "Use constant iterators and values of a temporary counting range"
clauses = ["stmt.expand", "stmt.ranged"]
mode = "run"
result = 42
years = [26]
*/
#include <ranges>
constexpr int f() {
  int result = 0;
  template for (constexpr auto x : std::views::iota(1, 7)) {
    static_assert(x > 0 && x < 7);
    result += x;
  }
  return result;
}
int main() { return 2 * f(); }
