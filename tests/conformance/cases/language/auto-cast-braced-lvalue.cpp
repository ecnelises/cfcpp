/* cf-test
purpose = "Form a scalar prvalue from a braced lvalue."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>
int main() {
  int i = 42;
  static_assert(std::is_same_v<decltype(auto{i}), int>);
  return auto{(i)};
}
