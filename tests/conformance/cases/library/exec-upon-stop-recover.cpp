/* cf-test
purpose = "Hide the stopped completion after recovery."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd = upon_stopped(Source<Z>{}, []() { return 42; });
static_assert(!Scheduled<set_stopped_t, decltype(snd)>);

static_assert(!Domain<set_stopped_t, decltype(snd)>);
int main() { return 42; }
