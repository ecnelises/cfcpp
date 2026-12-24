/* cf-test
purpose = "Copy a returned aggregate prvalue."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>
struct A {
  int n;
};
constexpr A make() { return {42}; }
int main() {
  static_assert(std::is_same_v<decltype(auto(make())), A>);
  return auto(make()).n;
}
