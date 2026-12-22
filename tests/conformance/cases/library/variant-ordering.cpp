/* cf-test
purpose = "Three-way comparison orders distinct alternatives by index"
clauses = ["variant.relops"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, long> x = 42L, y = 21L, z = 43;
  if ((x <=> z) <= 0)
    return 1;
  return (x <=> y) > 0 ? 42 : 2;
}
