/* cf-test
purpose = "Positions before zero are available on an unbounded repetition"
clauses = ["range.repeat.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  auto r = std::views::repeat(42);
  auto i = r.begin();
  --i;
  i -= 3;
  return i - r.begin() == -4 ? *i : 0;
}
