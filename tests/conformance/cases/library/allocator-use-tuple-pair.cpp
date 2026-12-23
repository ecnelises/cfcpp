/* cf-test
purpose = "Perform piecewise allocator construction for a pair nested in a tuple."
clauses = ["allocator.uses.construction","tuple.cnstr"]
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
  std::tuple<P> t(std::allocator_arg, A{}, std::pair(7, 5));
  return std::get<0>(t).first.n + std::get<0>(t).second.n;
}
