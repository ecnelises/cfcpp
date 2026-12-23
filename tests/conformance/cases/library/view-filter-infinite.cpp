/* cf-test
purpose = "Limit an unbounded filter to its first four multiples of seven."
clauses = ["range.filter.overview","range.take"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  auto v = std::views::iota(0) |
           std::views::filter([](int x) { return x % 7 == 0; }) |
           std::views::take(4);
  int n = 0;
  for (int x : v)
    n += x;
  return n;
}
