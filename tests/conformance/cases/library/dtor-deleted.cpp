/* cf-test
purpose = "A deleted destructor makes the containing type and arrays of it non-destructible."
clauses = ["meta.unary.prop","class.dtor","except.spec"]
mode = "constexpr"
*/
#include <type_traits>
#include <utility>
struct Item {
  ~Item() = delete;
};
struct Outer {
  Item item;
};
static_assert(!std::is_destructible_v<Item>);
static_assert(!std::is_destructible_v<Outer[2]>);
static_assert(!std::is_trivially_destructible_v<Outer>);
static_assert(!std::is_constructible_v<Outer>);
static_assert(!std::is_move_constructible_v<Item>);
