/* cf-test
purpose = "Excessive counts clamp to the end of a finite range"
clauses = ["range.take.overview","range.drop.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{42, 0};
  auto part = std::views::take(22);
  auto v = a | part;
  auto e = v | std::views::drop(8);
  return v.size() == 2 && e.empty() ? v.front() : 0;
}
