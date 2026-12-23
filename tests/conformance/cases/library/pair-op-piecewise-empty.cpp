/* cf-test
purpose = "An empty argument tuple value-initializes the first member"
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
  X() : n(40) {}
  X(const X &) = delete;
};
int main() {
  std::pair<X, int> p(std::piecewise_construct, std::tuple<>{},
                      std::make_tuple(2));
  return p.first.n + p.second;
}
