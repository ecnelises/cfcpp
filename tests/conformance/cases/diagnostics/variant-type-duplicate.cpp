/* cf-test
purpose = "Type access requires the requested type to occur exactly once"
clauses = ["variant.get"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <variant>
int main() {
  std::variant<int, int> x;
  return std::get<int>(x); // cf-fail
}
