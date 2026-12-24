/* cf-test
purpose = "Require an lvalue output iterator and allow single-pass input."
clauses = ["uninitialized.copy", "specialized.destroy"]
mode = "run"
result = 42
*/
#include <iterator>
#include <memory>
using P = std::move_iterator<int *>;
template <class I>
concept Copy = requires(int *src, I dst) {
  std::ranges::uninitialized_copy(src, src + 1, dst, dst);
};
template <class I>
concept Destroy = requires(I i) { std::ranges::destroy(i, i); };
static_assert(!Copy<P> && !Destroy<P>);
static_assert(Copy<int *> && Destroy<int *>);
int main() { return 42; }
