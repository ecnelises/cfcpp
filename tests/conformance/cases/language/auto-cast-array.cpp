/* cf-test
purpose = "Decay an array into a pointer."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>
int main() {
  int a[2] = {0, 42};
  static_assert(std::is_same_v<decltype(auto(a)), int *>);
  return auto(a)[1];
}
