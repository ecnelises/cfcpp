/* cf-test
purpose = "Let a generic constructor bind the original derived argument."
clauses = ["meta.unary.prop", "over.match.ctor"]
mode = "run"
result = 42
*/
#include <type_traits>
struct D;
struct B {
  template<class T> B(const T &) noexcept;
};
struct D : private B {};
static_assert(std::is_constructible_v<B, D const &>);
int main() { return 42; }
