/* cf-test
purpose = "A count larger than a singleton does not extend its range"
clauses = ["range.take.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  auto r = std::views::single(42) | std::views::take(2);
  return r[0];
}
