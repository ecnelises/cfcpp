/* cf-test
purpose = "Deduce a pointer to const from a string literal."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>
int main() {
  using T = decltype(auto("hello"));
  static_assert(std::is_same_v<T, const char *>);
  return auto("*")[0];
}
