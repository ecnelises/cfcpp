/* cf-test
purpose = "Preserve the member pointer type."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>
struct M {
  int x;
};
int main() {
  int M::*p = &M::x;
  static_assert(std::is_same_v<decltype(auto(p)), int M::*>);
  M m{42};
  return m.*auto(p);
}
