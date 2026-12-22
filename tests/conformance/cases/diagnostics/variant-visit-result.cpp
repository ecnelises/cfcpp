/* cf-test
purpose = "All alternatives must yield the same deduced result type for visitation"
clauses = ["variant.visit"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <variant>
int main() {
  std::variant<int, long> x = 42;
  return std::visit([](auto a) { return a; }, x); // cf-fail
}
