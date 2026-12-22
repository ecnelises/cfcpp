/* cf-test
purpose = "The error type returned by and_then must match its input error type."
clauses = ["expected.object.monadic"]
mode = "diagnose"
years = [23,26]
code = "E.static_assert"
*/
#include <expected>
int main() {
  std::expected<int, int> value(42);
  auto wrong = [](int n) { return std::expected<int, long>(n); };
  auto bad = value.and_then(wrong); // cf-fail
}
