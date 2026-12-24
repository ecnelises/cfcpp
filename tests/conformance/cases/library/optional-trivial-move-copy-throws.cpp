/* cf-test
purpose = "Preserve trivial moves when copying can throw"
clauses = ["optional.ctor", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <optional>
#include <type_traits>
#include <utility>
struct X {
  int n;
  X(int n) : n(n) {}
  X(const X &) { throw 3; }
  X(X &&) = default;
};
static_assert(std::is_trivially_move_constructible_v<std::optional<X>>);
int main() {
  std::optional<X> x{std::in_place, 42};
  auto y = std::move(x);
  return y->n;
}
