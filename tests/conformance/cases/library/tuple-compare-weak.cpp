/* cf-test
purpose = "Less-than comparisons yield a weak ordering for a legacy type"
clauses = ["tuple.rel"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
struct K {
  int n;
  friend bool operator<(K a, K b) { return a.n < b.n; }
};
int main() {
  auto t = std::make_tuple(1, K{42}), u = std::make_tuple(1, K{43});
  static_assert(std::is_same_v<decltype(t <=> u), std::weak_ordering>);
  return t < u ? 42 : 0;
}
