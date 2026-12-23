/* cf-test
purpose = "Reconstruct both pair members in allocator-provided storage."
clauses = ["allocator.uses.construction"]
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
int main() {
  using P = std::pair<Prefix, Suffix>;
  std::allocator<P> a;
  auto p = a.allocate(1);
  auto q = std::uninitialized_construct_using_allocator(p, A{}, 2, 10);
  int n = q->first.n + q->second.n;
  std::destroy_at(p);
  a.deallocate(p, 1);
  return n;
}
