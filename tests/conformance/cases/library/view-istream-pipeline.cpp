/* cf-test
purpose = "Filter and transform a single-pass stream into a vector."
clauses = ["range.istream.overview", "range.istream.iterator", "range.istream.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <ranges>
#include <sstream>
#include <vector>
int main() {
  std::istringstream s("1 2 3 4 5 6 7");
  auto odd = [](int n) { return n % 2 != 0; };
  auto triple = [](int n) { return n * 3; };
  auto items = std::views::istream<int>(s) | std::views::filter(odd) |
               std::views::transform(triple) | std::ranges::to<std::vector>();
  return items.size() == 4 && items[0] == 3 && items[3] == 21 ? 42 : 1;
}
