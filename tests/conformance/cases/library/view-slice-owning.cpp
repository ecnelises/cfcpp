/* cf-test
purpose = "A temporary vector stays alive in a chain of owning adaptors"
clauses = ["range.take.overview","range.drop.overview","range.owning.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
#include <vector>
int main() {
  auto r =
      std::vector<int>{1, 40, 2, 9} | std::views::drop(1) | std::views::take(2);
  return r[0] + r[1];
}
