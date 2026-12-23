/* cf-test
purpose = "Both members can be immovable during piecewise construction"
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
  X(int a, int b) : n(a + b) {}
  X(const X &) = delete;
};
int main() {
  std::pair<X, X> p(std::piecewise_construct, std::make_tuple(15, 25),
                    std::make_tuple(1, 1));
  return p.first.n + p.second.n;
}
