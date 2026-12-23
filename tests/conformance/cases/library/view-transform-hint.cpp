/* cf-test
purpose = "Forward the C++26 reservation hint of the underlying range."
clauses = ["range.transform.view","range.prim.size.hint"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {14, 21, 30};
  auto v = a | std::views::transform([](int x) { return x * 2; });
  return v.reserve_hint() == 3 && std::ranges::reserve_hint(v) == 3 ? v[1] : 1;
}
