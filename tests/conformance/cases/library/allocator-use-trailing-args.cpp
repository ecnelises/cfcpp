/* cf-test
purpose = "A trailing allocator argument list preserves the lvalue and const allocator references."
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
  A a;
  int n = 32;
  auto b = std::uses_allocator_construction_args<Suffix>(a, n);
  static_assert(std::is_same_v<decltype(b), std::tuple<int &, const A &>>);
  return std::make_from_tuple<Suffix>(b).n;
}
