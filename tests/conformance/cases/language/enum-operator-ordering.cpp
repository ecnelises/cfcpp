/* cf-test
purpose = "A rewritten three-way comparison also suppresses exact built-in relational operators."
clauses = ["over.match.oper", "over.built", "over.match.best"]
mode = "run"
result = 42
*/
#include <compare>
enum class E { one, two };
constexpr auto operator<=>(E a, E b) {
  return static_cast<int>(b) <=> static_cast<int>(a);
}
static_assert(E::two < E::one);
static_assert(E::one >= E::two);
int main() { return 42; }
