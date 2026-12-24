/* cf-test
purpose = "Preserve trivial moves for values with deleted copy constructors"
clauses = ["optional.ctor", "meta.unary.prop"]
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
static_assert(std::is_trivially_move_constructible_v<O> &&
              !std::is_copy_constructible_v<O>);
int main() {
  O x{std::in_place, 42};
  O y = std::move(x);
  return y->n;
}
