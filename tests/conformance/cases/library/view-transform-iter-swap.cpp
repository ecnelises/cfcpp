/* cf-test
purpose = "Swap underlying values through a reference-preserving projection."
clauses = ["range.transform.iterator","iterator.cust.swap"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {21, 42};
  auto v = a | std::views::transform([](int &x) -> int & { return x; });
  std::ranges::iter_swap(v.begin(), v.begin() + 1);
  return a[0];
}
