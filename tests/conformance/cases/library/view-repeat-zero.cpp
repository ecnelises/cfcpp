/* cf-test
purpose = "A finite empty view remains empty after taking a prefix"
clauses = ["range.repeat.view","range.take.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  auto r = std::views::repeat(42, 0);
  auto x = std::views::take(r, 3);
  return x.empty() ? 42 : 0;
}
