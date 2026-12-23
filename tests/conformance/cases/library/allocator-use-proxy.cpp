/* cf-test
purpose = "Delay conversion to a pair until the proxy can reconstruct allocator-aware elements."
clauses = ["allocator.uses.construction"]
mode = "run"
result = 42
hosted = true
years = [23,26]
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
using P = std::pair<Prefix, Suffix>;
struct C {
  operator P() const { return P(2, 10); }
};
int main() {
  auto p = std::make_obj_using_allocator<P>(A{}, C{});
  return p.first.n + p.second.n;
}
