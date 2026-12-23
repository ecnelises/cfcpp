/* cf-test
purpose = "Test allocator detection and tuple specialization with compatible and incompatible allocators."
clauses = ["tuple.traits","allocator.uses.trait"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <tuple>
#include <utility>
using A = std::allocator<int>;
struct Prefix {
  using allocator_type = A;
  int n;
  Prefix(int v = 0) : n(v) {}
  Prefix(std::allocator_arg_t, const A &, int v = 0) : n(v + 20) {}
  Prefix(std::allocator_arg_t, const A &, const Prefix &p) : n(p.n + 20) {}
};
struct Suffix {
  using allocator_type = A;
  int n;
  Suffix(int v = 0) : n(v) {}
  Suffix(int v, const A &) : n(v + 10) {}
  Suffix(const A &) : n(10) {}
  Suffix(const Suffix &p, const A &) : n(p.n + 10) {}
};
static_assert(std::uses_allocator_v<std::tuple<int>, A>);
static_assert(std::uses_allocator<Prefix, A>::value);
static_assert(!std::uses_allocator_v<int, A>);
static_assert(!std::uses_allocator_v<Prefix, int>);
int main() { return 42; }
