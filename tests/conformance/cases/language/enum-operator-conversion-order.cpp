/* cf-test
purpose = "Use a direct enum comparison in preference to a conversion-based three-way comparison."
clauses = ["over.match.oper", "over.built", "over.match.best"]
mode = "run"
result = 42
*/
#include <compare>
enum class K { low, high };
struct X {
  constexpr X(K) {}
};
constexpr auto operator<=>(X, K) { return std::strong_ordering::equal; }
static_assert(K::low < K::high);
static_assert(K::high > K::low);
int main() { return K::high > K::low ? 42 : 0; }
