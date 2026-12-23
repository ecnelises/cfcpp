/* cf-test
purpose = "Expose the matched iterator by const reference in the lvalue observer."
clauses = ["range.filter.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {1, 42};
  auto v = a | std::views::filter([](int x) { return x > 10; });
  auto i = v.begin();
  static_assert(std::is_same_v<decltype(i.base()), int *const &>);
  return i.base() == a + 1 ? *i : 1;
}
