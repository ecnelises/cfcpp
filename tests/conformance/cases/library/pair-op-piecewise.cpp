/* cf-test
purpose = "Piecewise construction can directly initialize an immovable first element"
clauses = ["pairs.pair","pair.piecewise"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
#include <tuple>
struct S {
  int a;
  S(int x, int y) : a(x + y) {}
  S(const S &) = delete;
};
int main() {
  std::pair<S, int> p(std::piecewise_construct, std::make_tuple(15, 25),
                      std::make_tuple(2));
  return p.first.a + p.second;
}
