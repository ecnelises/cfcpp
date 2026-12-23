/* cf-test
purpose = "Adapt a shallow-const view to read-only iterator and data access"
clauses = ["range.access.cbegin","range.prim.cdata","range.refinements"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
struct View {
  int *p;
  int *begin() const { return p; }
  int *end() const { return p + 2; }
};
static_assert(!std::ranges::constant_range<const View>);
int main() {
  int a[] = {1, 41};
  View v{a};
  auto i = std::ranges::cbegin(v);
  static_assert(std::same_as<decltype(i), std::basic_const_iterator<int *>>);
  static_assert(std::same_as<decltype(std::ranges::cdata(v)), const int *>);
  return std::ranges::cend(v) - i == 2 ? *i + *std::ranges::crbegin(v) : 0;
}
