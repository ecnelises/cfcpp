/* cf-test
purpose = "Omit the error resource for an infallible transfer."
clauses = ["exec.snd.general", "exec.get.compl.domain", "exec.get.compl.sched", "exec.continues.on"]
mode = "run"
result = 42
years = [26]
*/
#include "delivery_source.hpp"
constexpr auto snd = continues_on(just(1), Sch<V>{40});
static_assert(!Scheduled<set_error_t, decltype(snd)>);

static_assert(!Domain<set_error_t, decltype(snd)>);
int main() { return 42; }
