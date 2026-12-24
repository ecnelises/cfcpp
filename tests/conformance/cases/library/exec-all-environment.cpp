/* cf-test
purpose = "Compute concatenated signatures in a receiver environment"
clauses = ["exec.when.all", "exec.cmplsig"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(when_all(just(1), just(2L)));
static_assert(std::same_as<completion_signatures_of_t<S, env<>>,
                           completion_signatures<set_value_t(int, long)>>);
int main() { return 42; }
