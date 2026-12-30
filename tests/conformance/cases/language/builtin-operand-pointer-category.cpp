/* cf-test
purpose = "Unary plus on a converted pointer lvalue produces a prvalue."
clauses = ["over.built", "expr.unary.op"]
mode = "run"
result = 42
*/
#include <type_traits>
struct C {
  int *p;
  operator int *&() { return p; }
};
int main() {
  C c{};
  static_assert(std::is_same_v<decltype(+c), int *>);
  return +c ? 0 : 42;
}
