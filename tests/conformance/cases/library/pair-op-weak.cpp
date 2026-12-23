/* cf-test
purpose = "A legacy less-than operation supplies a weak ordering"
clauses = ["pairs.spec"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
struct X {
  int n;
  friend constexpr bool operator<(X a, X b) { return a.n < b.n; }
};
int main() {
  std::pair<X, int> a(X{2}, 40), b(X{4}, 0);
  static_assert(std::same_as<decltype(a <=> b), std::weak_ordering>);
  return (a <=> b) < 0 ? a.first.n + a.second : 0;
}
