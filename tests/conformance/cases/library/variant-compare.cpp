/* cf-test
purpose = "Relational operators first compare indices and then equal-index values"
clauses = ["variant.relops"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, long> x = 42, y = 21L, z = 42;
  if (!(x == z) || x == y || x != z)
    return 1;
  return (x < y) && (x <= y) && (y > x) && (y >= x) ? 42 : 2;
}
