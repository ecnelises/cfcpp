/* cf-test
purpose = "Keep a dependent child query unavailable without its scheduler."
clauses = ["exec.snd.general", "exec.get.compl.sched", "exec.get.compl.domain", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <type_traits>

namespace ex = std::execution;
using namespace ex;
using S = decltype(read_env(get_scheduler) | then([](auto) { return 42; }));
static_assert(!std::is_invocable_v<get_completion_domain_t<set_value_t>,
                                   env_of_t<S>, env<>>);
int main() { return 42; }
