/* cf-test
purpose = "Consume a nonthrowing error completion."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd = upon_error(Source<X>{}, [](int) noexcept { return 42; });
static_assert(!Scheduled<set_error_t, decltype(snd)>);

static_assert(!Domain<set_error_t, decltype(snd)>);
int main() { return 42; }
