/* cf-test
purpose = "Discard top-level const in a parenthesized auto conversion."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>
int main() {
  const int x = 42;
  static_assert(std::is_same_v<decltype(auto(x)), int>);
  return auto(x);
}
