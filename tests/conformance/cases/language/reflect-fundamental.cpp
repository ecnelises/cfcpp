/* cf-test
purpose = "The reflection type is a fundamental scalar and structural type"
clauses = ["expr.reflect", "meta.unary.cat", "meta.unary.prop"]
mode = "run"
result = 42
years = [26]
*/
#include <type_traits>
using I = decltype(^^::);
static_assert(std::is_reflection_v<const I>);
static_assert(std::is_scalar_v<I>);
static_assert(std::is_fundamental_v<I>);
static_assert(!std::is_compound_v<I>);
static_assert(std::is_structural_v<I>);
int main() { return 42; }
