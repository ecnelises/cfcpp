/* cf-test
purpose = "Signed differences advance and retreat an unsigned index"
clauses = ["range.repeat.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  auto r = std::views::repeat(35, 7u);
  static_assert(std::is_same_v<decltype(r.size()), unsigned>);
  auto i = r.begin();
  i += 6;
  i -= 3;
  return i[2] + (r.end() - i) + 3;
}
