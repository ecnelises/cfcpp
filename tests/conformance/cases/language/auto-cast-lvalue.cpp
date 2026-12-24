/* cf-test
purpose = "Ignore redundant parentheses around a const lvalue."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>
int main() {
  const int i = 42;
  static_assert(std::is_same_v<decltype(auto((i))), int>);
  return auto((i));
}
