/* cf-test
purpose = "A nonthrowing function with a reference parameter can be applied to a pair"
clauses = ["tuple.apply"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <tuple>
#include <utility>
int inc(int &x, int n) noexcept { return x += n; }
int main() {
  std::pair p(40, 2);
  static_assert(noexcept(std::apply(inc, p)));
  return std::apply(inc, p);
}
