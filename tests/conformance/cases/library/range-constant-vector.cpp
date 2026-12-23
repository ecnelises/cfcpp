/* cf-test
purpose = "Prefer the constant overload of a vector and preserve pointer qualification"
clauses = ["range.access.cbegin","range.access.cend","range.prim.cdata"]
mode = "run"
result = 42
hosted = true
years = [20,23,26]
*/
#include <ranges>
#include <vector>
int main() {
  std::vector<int> v{42};
  auto i = std::ranges::cbegin(v);
  static_assert(std::same_as<decltype(i), std::vector<int>::const_iterator>);
  static_assert(std::same_as<decltype(std::ranges::cdata(v)), const int *>);
  return std::ranges::cend(v) - i == 1 ? *std::ranges::crbegin(v) : 0;
}
