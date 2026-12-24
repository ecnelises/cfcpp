/* cf-test
purpose = "Do not attach an error resource to a nonthrowing bulk function."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.bulk"]
mode = "run"
result = 42
years = [26]
*/
#include "channel_source.hpp"
constexpr auto snd =
    bulk_unchunked(Source<V>{}, seq, 3, [](int, int &) noexcept {});
static_assert(!Scheduled<set_error_t, decltype(snd)>);

static_assert(!Domain<set_error_t, decltype(snd)>);
int main() { return 42; }
