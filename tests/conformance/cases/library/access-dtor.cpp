/* cf-test
purpose = "A private destructor is not usable by unrelated traits or implicit subobject destruction."
clauses = ["class.dtor","class.access","meta.unary.prop"]
mode = "constexpr"
*/
#include <type_traits>
class Base {
  ~Base() = default;
};
struct D : Base {};
struct Item {
  Base b;
};
static_assert(!std::is_destructible_v<Base>);
static_assert(!std::is_destructible_v<D>);
static_assert(!std::is_destructible_v<Item>);
int main() { return 42; }
