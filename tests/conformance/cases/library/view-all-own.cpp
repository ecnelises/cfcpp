/* cf-test
purpose = "Own a temporary vector passed to all"
clauses = ["range.owning.view","range.all"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
namespace r = std::ranges;
#include <vector>
int main() {
  auto s = std::views::all(std::vector<int>{40, 2});
  static_assert(std::same_as<decltype(s), r::owning_view<std::vector<int>>>);
  return s.front() + s.size();
}
