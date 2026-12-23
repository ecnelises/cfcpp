/* cf-test
purpose = "Forwarding references from the first tuple preserves the original lvalue"
clauses = ["pairs.pair","pair.piecewise"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
#include <tuple>
struct X {
  int n;
  X(int &a, int b) : n(a + b) { ++a; }
  X(const X &) = delete;
};
int main() {
  int a = 20;
  std::pair<X, int> r(std::piecewise_construct, std::tuple<int &, int>(a, 1),
                      std::tuple<>{});
  return r.first.n + a;
}
