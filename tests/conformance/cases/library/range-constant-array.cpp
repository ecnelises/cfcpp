/* cf-test
purpose = "Use const range access for both directions of an array"
clauses = ["range.access.cbegin","range.access.cend","range.access.crbegin","range.access.crend","range.prim.cdata"]
mode = "run"
result = 42
hosted = true
years = [20,23,26]
*/
#include <ranges>
constexpr int f() {
  int a[] = {1, 41};
  auto i = std::ranges::cbegin(a);
  auto j = std::ranges::crbegin(a);
  static_assert(std::same_as<decltype(i), const int *>);
  return std::ranges::cdata(a) == i && std::ranges::cend(a) - i == 2 &&
                 std::ranges::crend(a) - j == 2
             ? *i + *j
             : 0;
}
static_assert(f() == 42);
int main() { return f(); }
