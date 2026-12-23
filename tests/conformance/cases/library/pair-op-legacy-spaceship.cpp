/* cf-test
purpose = "The existence of a spaceship operator alone does not guarantee strong ordering"
clauses = ["pairs.spec"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
#include <compare>
struct X {
  int n;
  friend constexpr auto operator<=>(X a, X b) { return a.n <=> b.n; }
};
using P = std::pair<X, int>;
int main() {
  P a(X{42}, 0), b(X{43}, 0);
  static_assert(std::is_same_v<decltype(a <=> b), std::weak_ordering>);
  return a < b ? a.first.n : 0;
}
