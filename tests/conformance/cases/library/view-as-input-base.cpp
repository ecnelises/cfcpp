/* cf-test
purpose = "Expose the iterator by reference or value according to value category."
clauses = ["range.as.input.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {20, 22};
  auto v = a | std::views::as_input;
  auto i = v.begin();
  static_assert(std::is_same_v<decltype(i.base()), int *const &>);
  static_assert(noexcept(i.base()));
  auto p = std::move(i).base();
  return p == a && v.base().begin() == a && std::move(v).base().end() == a + 2
             ? 42
             : 1;
}
