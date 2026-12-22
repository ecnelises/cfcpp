/* cf-test
purpose = "An explicit result type permits different alternative return types"
clauses = ["variant.visit"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, long> x = 41;
  return std::visit<int>([](auto a) { return a + 1; }, x);
}
