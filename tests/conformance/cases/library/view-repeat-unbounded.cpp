/* cf-test
purpose = "An unbounded repetition supports direct indexing"
clauses = ["range.repeat.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  auto v = std::views::repeat(42);
  return v[22];
}
