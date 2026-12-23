/* cf-test
purpose = "A signed bound determines the iterator difference type"
clauses = ["range.repeat.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  auto r = std::views::repeat(21, short(2));
  static_assert(
      std::is_same_v<std::ranges::range_difference_t<decltype(r)>, short>);
  return *r.begin() * r.size();
}
