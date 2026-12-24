/* cf-test
purpose = "Concatenate the value signatures of multiple children"
clauses = ["exec.when.all", "exec.cmplsig"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
static_assert(!std::invocable<when_all_t>);
using S = decltype(when_all(just(1), just(2L)));
static_assert(sender<S>);
static_assert(sender_in<S>);
static_assert(std::same_as<completion_signatures_of_t<S>,
                           completion_signatures<set_value_t(int, long)>>);
int main() { return 42; }
