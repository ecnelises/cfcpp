/* cf-test
purpose = "Dropping from an unbounded repeat still evaluates the count expression"
clauses = ["range.drop.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  auto v = std::views::repeat(41);
  int n = 0;
  auto b = std::views::drop(v, ++n);
  return b[0] + n;
}
