/* cf-test
purpose = "Default construction is constrained by both element types"
clauses = ["pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
struct X {
  X(int) {}
};
using P = std::pair<X, int>;
static_assert(!std::is_default_constructible_v<P>);
int main() { return 42; }
