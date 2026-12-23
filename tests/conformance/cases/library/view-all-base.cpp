/* cf-test
purpose = "Preserve const data and move the base out of an owning view"
clauses = ["range.owning.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
namespace r = std::ranges;
#include <vector>
int main() {
  r::owning_view w(std::vector<int>{40, 2});
  const auto &t = w;
  static_assert(std::same_as<decltype(t.data()), const int *>);
  auto n = t.back();
  auto v = std::move(w).base();
  return n + v.front();
}
