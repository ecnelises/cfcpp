/* cf-test
purpose = "Avoid reporting a scheduler without an environment scheduler."
clauses = ["exec.snd.general", "exec.get.compl.sched", "exec.get.compl.domain", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>
#include <type_traits>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using S = decltype(just(42) | then([](int x) { return x; }));
static_assert(!std::is_invocable_v<get_completion_scheduler_t<set_value_t>,
                                   env_of_t<S>, env<>>);
static_assert(std::same_as<decltype(get_completion_domain<set_value_t>(
                               std::declval<env_of_t<S>>(), env<>{})),
                           default_domain>);
int main() { return 42; }
