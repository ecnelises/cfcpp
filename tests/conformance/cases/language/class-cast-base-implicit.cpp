/* cf-test
purpose = "A cast to a base class by value produces a prvalue"
clauses = ["expr.static.cast", "expr.type.conv", "dcl.init"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  int x;
};
struct D : B {};
int main() {
  D d{{42}};
  static_assert(std::is_same_v<decltype(static_cast<B>(d)), B>);
  return static_cast<B>(d).x;
}
