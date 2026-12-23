/* cf-test
purpose = "Reject const iteration through a non-const callable while preserving mutable access."
clauses = ["range.transform.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
struct N {
  int operator()(int x) { return x * 2; }
};
int main() {
  int a[] = {21};
  auto v = a | std::views::transform(N{});
  static_assert(!std::ranges::range<const decltype(v)>);
  return v.front();
}
