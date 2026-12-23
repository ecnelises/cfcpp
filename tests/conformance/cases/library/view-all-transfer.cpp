/* cf-test
purpose = "Move an owning view through all without a copy"
clauses = ["range.owning.view","range.all"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
namespace r = std::ranges;
#include <vector>
using V = std::vector<int>;
using T = std::views::all_t<V>;
static_assert(!std::copy_constructible<T>);
static_assert(r::view<T>);
static_assert(!r::borrowed_range<T>);
static_assert(std::same_as<std::views::all_t<T>, T>);
int main() {
  T s(V{40, 2});
  auto t = std::move(s) | std::views::all;
  return t.front() + t.size();
}
