/* cf-test
purpose = "A template requiring an argument suppresses implicit default construction in its owner."
clauses = ["class.default.ctor", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  template<class T> B(T) {}
};
struct D {
  B b;
};
static_assert(!std::is_default_constructible_v<D>);
int main() { return 42; }
