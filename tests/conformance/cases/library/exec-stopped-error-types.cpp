/* cf-test
purpose = "Preserve the error type across a scheduler environment"
clauses = ["exec.stopped.err", "exec.cmplsig"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(stopped_as_error(just_stopped(), 42));
static_assert(std::same_as<completion_signatures_of_t<S>,
                           completion_signatures<set_error_t(int)>>);
static_assert(std::same_as<completion_signatures_of_t<S, env<>>,
                           completion_signatures<set_error_t(int)>>);
int main() { return 42; }
