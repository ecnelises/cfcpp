/* cf-test
purpose = "Missing elements in a parenthesized initializer are value-initialized, allowing an explicit default constructor."
clauses = ["dcl.init", "class.default.ctor", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Item {
  int n;
  explicit Item(int n = 20) noexcept : n(n) {}
};
struct Pair { int x; Item y; };
static_assert(std::is_nothrow_constructible_v<Pair, int>);
static_assert(std::is_nothrow_constructible_v<Item[2], Item>);
int main() {
  Pair pair(1);
  Item items[2](Item(1));
  return pair.x + pair.y.n + items[0].n + items[1].n;
}
