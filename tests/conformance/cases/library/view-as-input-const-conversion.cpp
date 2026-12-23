/* cf-test
purpose = "Convert a mutable owning iterator to its const counterpart."
clauses = ["range.as.input.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
#include <vector>
int main() {
  auto v = std::views::as_input(std::vector<int>{20, 22});
  const auto &c = v;
  static_assert(!std::ranges::borrowed_range<decltype(v)>);
  auto i = v.begin();
  decltype(c.begin()) ci = std::move(i);
  int n = *ci;
  ++ci;
  return n + *ci;
}
