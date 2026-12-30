/* cf-test
purpose = "A deleted template makes a containing array and its parent non-constructible."
clauses = ["class.default.ctor", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  template<class T = int> B() = delete;
};
struct C {
  B items[3];
};
struct D {
  C c;
};
static_assert(!std::is_default_constructible_v<D>);
int main() { return 42; }
