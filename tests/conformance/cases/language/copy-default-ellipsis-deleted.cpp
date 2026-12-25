/* cf-test
purpose = "A type mismatch defines a copy constructor with an extra ellipsis as deleted on its first defaulted declaration."
clauses = ["dcl.fct.def.default", "class.copy.ctor"]
mode = "run"
result = 42
*/
#include <type_traits>
struct X {
  X(const X&, ...) = default;
};
static_assert(!std::is_copy_constructible_v<X>);
int main() { return 42; }
