/* cf-test
purpose = "Support default construction and move assignment without copying."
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
  auto v = std::views::as_input(a);
  auto i = v.begin();
  auto j = std::move(i);
  ++j;
  decltype(j) k;
  k = std::move(j);
  return k.base() == a + 1 ? *k + *v.begin() : 1;
}
