/* cf-test
purpose = "Deduce a class prvalue from a braced aggregate operand."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>
struct A {
  int n;
};
int main() {
  A a{42};
  static_assert(std::is_same_v<decltype(auto{a}), A>);
  return auto{a}.n;
}
