/* cf-test
purpose = "Both adaptors preserve an empty_view specialization"
clauses = ["range.take.overview","range.drop.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  auto t = std::views::empty<int> | std::views::take(8);
  auto d = std::views::drop(t, 3);
  static_assert(std::is_same_v<decltype(d), std::ranges::empty_view<int>>);
  return d.empty() ? 42 : 0;
}
