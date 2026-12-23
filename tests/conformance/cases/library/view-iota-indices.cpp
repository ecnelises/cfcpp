/* cf-test
purpose = "Preserve unsigned index type in the indices factory"
clauses = ["range.iota.overview"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
int main() {
  auto s = v::indices(41u);
  static_assert(std::same_as<decltype(s), r::iota_view<unsigned, unsigned>>);
  return s.size() + s[1];
}
