/* cf-test
purpose = "Allow const lvalue binding without accepting an owning temporary"
clauses = ["range.ref.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
#include <vector>
using V = std::vector<int>;
static_assert(!std::constructible_from<r::ref_view<const V>, V>);
static_assert(std::constructible_from<r::ref_view<const V>, V &>);
int main() {
  V v{40, 2};
  r::ref_view<const V> a = v;
  return a.front() + a.size();
}
