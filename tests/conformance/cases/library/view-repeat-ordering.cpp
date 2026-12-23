/* cf-test
purpose = "Iterator comparisons and differences use positions"
clauses = ["range.repeat.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  auto v = std::views::repeat(42, 3u);
  auto i = v.begin();
  auto j = v.end();
  return i != j && i < j && j > i && i + 3 == j && i - j == -3 ? *(j - 1) : 0;
}
