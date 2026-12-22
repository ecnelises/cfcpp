/* cf-test
purpose = "Single-variant visitation dispatches to the active alternative"
clauses = ["variant.visit"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, long> x = 21L;
  return std::visit([](auto a) { return int(a) * 2; }, x);
}
