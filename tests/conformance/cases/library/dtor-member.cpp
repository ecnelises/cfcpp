/* cf-test
purpose = "A multidimensional array member contributes the destructor of its element type."
clauses = ["meta.unary.prop","class.dtor","except.spec"]
mode = "constexpr"
*/
#include <type_traits>
#include <utility>
struct Item {
  ~Item() noexcept(false) {}
};
struct Outer {
  Item items[2][3];
};
static_assert(!std::is_nothrow_destructible_v<Outer>);
static_assert(!std::is_nothrow_destructible<Item[4][2]>::value);
static_assert(!std::is_trivially_destructible_v<Outer>);
static_assert(!noexcept(delete std::declval<Outer *>()));
