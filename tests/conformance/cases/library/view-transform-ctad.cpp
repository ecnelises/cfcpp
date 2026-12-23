/* cf-test
purpose = "Deduce a reference view from an array and expose the copied base."
clauses = ["range.transform.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {20, 22};
  auto f = [](int x) { return x; };
  std::ranges::transform_view v(a, f);
  static_assert(
      std::is_same_v<decltype(v),
                     std::ranges::transform_view<std::ranges::ref_view<int[2]>,
                                                 decltype(f)>>);
  return v.base()[0] + v[1];
}
