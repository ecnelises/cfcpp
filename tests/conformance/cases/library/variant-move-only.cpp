/* cf-test
purpose = "A variant containing a unique owner is movable and cannot be copied"
clauses = ["variant.ctor","variant.get"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
#include <memory>
using P = std::unique_ptr<int>;
using V = std::variant<int, P>;
static_assert(!std::is_copy_constructible_v<V>);
static_assert(std::is_move_constructible_v<V>);
int main() {
  V a = std::make_unique<int>(42);
  V b = std::move(a);
  return std::get<P>(a) ? 0 : *std::get<P>(b);
}
