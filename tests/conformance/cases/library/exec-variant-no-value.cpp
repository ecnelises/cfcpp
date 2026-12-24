/* cf-test
purpose = "Avoid assuming a value completion for an error-only variant sender."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.into.variant"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd = into_variant(Source<X>{});
static_assert(!Scheduled<set_value_t, decltype(snd)>);

static_assert(!Domain<set_value_t, decltype(snd)>);
int main() { return 42; }
