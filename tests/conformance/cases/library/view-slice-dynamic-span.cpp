/* cf-test
purpose = "A dynamic span remains a dynamic span when dropped"
clauses = ["range.drop.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <span>
int main() {
  int a[]{1, 40, 2};
  std::span<int> s(a);
  auto r = s | std::views::drop(1);
  static_assert(std::is_same_v<decltype(r), std::span<int>>);
  return *r.begin() + r.size();
}
