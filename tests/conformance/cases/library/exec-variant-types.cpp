/* cf-test
purpose = "Collapse the result type into a variant of tuples"
clauses = ["exec.into.variant", "exec.cmplsig"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>
#include <tuple>
#include <variant>

namespace ex = std::execution;
using namespace ex;
using S = decltype(into_variant(just(4)));
using V = std::variant<std::tuple<int>>;
static_assert(std::same_as<completion_signatures_of_t<S>,
                           completion_signatures<set_value_t(V)>>);
int main() { return 42; }
