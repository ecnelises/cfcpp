/* cf-test
purpose = "Two-variant visitation preserves the order of arguments"
clauses = ["variant.visit"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, long> x = 40L, y = 2;
  return std::visit([](auto a, auto b) { return int(a + b); }, x, y);
}
