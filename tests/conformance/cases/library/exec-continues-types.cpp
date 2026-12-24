/* cf-test
purpose = "Inspect the completion signatures and tag of a transfer"
clauses = ["exec.continues.on", "exec.cmplsig"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(continues_on(just(4), inline_scheduler{}));
static_assert(std::same_as<tag_of_t<S>, continues_on_t>);
static_assert(std::same_as<completion_signatures_of_t<S>,
                           completion_signatures<set_value_t(int)>>);
int main() { return 42; }
