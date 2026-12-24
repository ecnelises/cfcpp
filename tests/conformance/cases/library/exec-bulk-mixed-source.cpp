/* cf-test
purpose = "Join forwarded and local errors for chunked bulk execution."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.bulk"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd =
    bulk_chunked(Source<V, X>{}, seq, 3, [](int, int, int &) {});
static_assert(!Scheduled<set_error_t, decltype(snd)>);

static_assert(std::same_as<decltype(get_completion_domain<set_error_t>(
                               get_env(snd), env<>{})),
                           indeterminate_domain<A, B>>);
int main() { return 42; }
