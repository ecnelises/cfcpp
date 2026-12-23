/* cf-test
purpose = "Evaluate ordering and backward indexing at compile time"
clauses = ["range.iota.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
constexpr bool test() {
  auto s = v::iota(3, 48);
  auto x = s.begin();
  auto y = x + 39;
  return x < y && y > x && y >= x && x <= y && (x <=> y) < 0 && *y == 42 &&
         y[-1] == 41;
}
static_assert(test());
int main() { return test() ? 42 : 0; }
