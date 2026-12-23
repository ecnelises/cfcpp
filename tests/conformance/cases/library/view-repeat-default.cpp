/* cf-test
purpose = "A value-initialized bound produces an empty view"
clauses = ["range.repeat.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  std::ranges::repeat_view<int, long> r;
  return r.begin() == r.end() && r.size() == 0 ? 42 : 0;
}
