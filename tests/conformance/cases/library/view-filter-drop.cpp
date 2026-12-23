/* cf-test
purpose = "Advance a drop view through the first filtered element."
clauses = ["range.filter.iterator","range.drop"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {0, 1, 20, 22};
  auto v =
      a | std::views::filter([](int x) { return x > 0; }) | std::views::drop(1);
  auto i = v.begin();
  int x = *i;
  return x + *++i;
}
