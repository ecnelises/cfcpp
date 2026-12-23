/* cf-test
purpose = "Zero count reaches the sentinel without advancing the source"
clauses = ["range.take.view","range.take.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  auto v = std::views::iota(0) | std::views::take(0);
  return v.begin() == v.end() ? 42 : 0;
}
