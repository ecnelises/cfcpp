/* cf-test
purpose = "Constrain copy operations and propagate nonthrowing move traits."
clauses = ["inplace.vector.overview"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
struct X {
  int n;
  constexpr X(int n) : n(n) {}
  X(const X &) = delete;
  X &operator=(const X &) = delete;
  constexpr X(X &&x) noexcept : n(x.n) { x.n = 0; }
  constexpr X &operator=(X &&x) noexcept {
    n = x.n;
    x.n = 0;
    return *this;
  }
};
using V = std::inplace_vector<X, 4>;
static_assert(!std::is_copy_constructible_v<V>);
static_assert(std::is_nothrow_move_constructible_v<V>);
int main() {
  V v;
  v.emplace_back(40);
  v.emplace_back(2);
  V b(std::move(v));
  V c;
  c.emplace_back(0);
  c = std::move(b);
  return c[0].n + c[1].n;
}
