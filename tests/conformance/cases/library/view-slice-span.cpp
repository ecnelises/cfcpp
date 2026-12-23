/* cf-test
purpose = "A fixed extent span becomes a dynamic extent span"
clauses = ["range.take.overview","range.drop.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
#include <span>
int main() {
  int a[]{7, 40, 2};
  auto v = std::span{a} | std::views::drop(1) | std::views::take(5);
  static_assert(std::same_as<decltype(v), std::span<int>>);
  return v.front() + v.back();
}
