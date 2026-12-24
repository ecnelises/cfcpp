/* cf-test
purpose = "Move-assign a trivial noncopyable value into a disengaged optional"
clauses = ["optional.assign", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <optional>
#include <type_traits>
#include <utility>
struct X {
  int n;
  constexpr X(int n) : n(n) {}
  X(const X &) = delete;
  X(X &&) = default;
  X &operator=(const X &) = delete;
  X &operator=(X &&) = default;
};
using O = std::optional<X>;
static_assert(std::is_trivially_move_assignable_v<O> &&
              !std::is_copy_assignable_v<O>);
constexpr int test() {
  O x{std::in_place, 42}, y;
  y = std::move(x);
  x = {};
  return y->n;
}
static_assert(test() == 42);
int main() { return test(); }
