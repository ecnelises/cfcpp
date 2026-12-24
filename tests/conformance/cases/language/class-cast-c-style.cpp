/* cf-test
purpose = "Class values in parenthesized type-id casts are prvalues"
clauses = ["expr.static.cast", "expr.type.conv", "dcl.init"]
mode = "run"
result = 42
*/
#include <type_traits>
struct X {
  int n;
};
int main() {
  X x{42};
  static_assert(std::is_same_v<decltype((X)x), X>);
  return ((X)x).n;
}
