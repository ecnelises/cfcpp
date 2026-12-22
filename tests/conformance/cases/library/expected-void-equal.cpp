/* cf-test
purpose = "Void results compare their states and compare errors only for two failures."
clauses = ["expected.void.eq"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  std::expected<void, int> a, b(std::unexpect, 42);
  std::expected<void, long> c, d(std::unexpect, 42);
  if (a != c || d != b || a == d || c == b)
    return 1;
  return b == std::unexpected(42) && std::unexpected(42) == d ? 42 : 2;
}
