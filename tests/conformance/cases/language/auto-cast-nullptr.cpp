/* cf-test
purpose = "Retain the null pointer type."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>
int main() {
  static_assert(std::is_same_v<decltype(auto(nullptr)), decltype(nullptr)>);
  return auto(nullptr) == nullptr ? 42 : 1;
}
