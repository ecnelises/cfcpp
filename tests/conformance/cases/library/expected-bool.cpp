/* cf-test
purpose = "Conversion to a bool value type preserves a zero value as false and an error as an error."
clauses = ["expected.object.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  std::expected<int, short> a(0), b(std::unexpect, 42);
  std::expected<bool, int> x(a), y(b);
  return x.has_value() && !*x && !y ? y.error() : 1;
}
