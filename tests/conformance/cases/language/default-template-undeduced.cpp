/* cf-test
purpose = "A template with a non-deducible parameter cannot initialize a member."
clauses = ["class.default.ctor", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  template<class T> B() {}
};
struct D {
  B b;
};
static_assert(!std::is_default_constructible_v<D>);
int main() { return 42; }
