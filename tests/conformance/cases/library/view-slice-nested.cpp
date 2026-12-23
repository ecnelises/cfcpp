/* cf-test
purpose = "A counted iterator over an unbounded iota models an iterator in nested adaptors"
clauses = ["range.take.view","range.drop.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  auto v = std::views::iota(20) | std::views::take(5) | std::views::drop(1) |
           std::views::take(2);
  return *v.begin() * 2;
}
