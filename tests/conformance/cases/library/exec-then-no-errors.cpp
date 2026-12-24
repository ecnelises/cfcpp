/* cf-test
purpose = "Remove an absent error channel."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd = then(Source<V>{}, [](int) noexcept { return 42; });
static_assert(!Scheduled<set_error_t, decltype(snd)>);

static_assert(!Domain<set_error_t, decltype(snd)>);
int main() { return 42; }
