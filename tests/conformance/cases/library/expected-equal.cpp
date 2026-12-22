/* cf-test
purpose = "Heterogeneous expected equality compares the selected alternatives and rewrites reversed operands."
clauses = ["expected.object.eq"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  std::expected<int, short> a(42), b(std::unexpect, 3);
  std::expected<long, int> c(42), d(std::unexpect, 3);
  if (a != c || b != d || c == b || a == d)
    return 1;
  if (a != 42 || 42 != a || b == 42 || 41 == a)
    return 2;
  if (std::unexpected(3) != b || d != std::unexpected(3L))
    return 3;
  if (a == std::unexpected(3))
    return 4;
  return 42;
}
