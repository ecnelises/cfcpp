/* cf-test
purpose = "A take_view over a reference to an array is borrowed and contiguous"
clauses = ["range.take.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  using R = std::ranges::ref_view<int[2]>;
  using T = std::ranges::take_view<R>;
  static_assert(std::ranges::borrowed_range<T> &&
                std::ranges::contiguous_range<T>);
  return 42;
}
