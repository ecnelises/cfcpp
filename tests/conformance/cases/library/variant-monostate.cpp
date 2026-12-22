/* cf-test
purpose = "Default variants beginning with monostate compare equal"
clauses = ["variant.monostate.relops","variant.monostate"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<std::monostate, int> a, b;
  return a == b && std::monostate{} == std::monostate{} ? 42 : 0;
}
