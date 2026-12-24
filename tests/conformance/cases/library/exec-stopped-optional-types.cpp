/* cf-test
purpose = "Form the optional value type without a receiver environment"
clauses = ["exec.stopped.opt"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>
#include <optional>

namespace ex = std::execution;
using namespace ex;
using S = decltype(just(42) | stopped_as_optional);
static_assert(sender_in<S>);
static_assert(
    std::same_as<completion_signatures_of_t<S>,
                 completion_signatures<set_value_t(std::optional<int>)>>);
int main() { return 42; }
