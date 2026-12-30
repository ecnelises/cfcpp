/* cf-test
purpose = "Preserve a better user constructor that accepts the derived argument directly."
clauses = ["meta.unary.prop", "over.match.ctor"]
mode = "run"
result = 42
*/
#include <type_traits>
struct D;
struct B {
  B(const D &) noexcept;
};
struct D : private B {};
static_assert(std::is_constructible_v<B, D const &>);
int main() { return 42; }
