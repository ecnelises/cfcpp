/* cf-test
purpose = "Use the value domain for a possible exception in a continuation."
clauses = ["exec.snd.general", "exec.get.compl.sched", "exec.get.compl.domain", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct Dom {};
constexpr auto e = prop{get_domain, Dom{}};
constexpr auto s = just(1) | then([](int x) { return x; });
static_assert(
    std::same_as<decltype(get_completion_domain<set_error_t>(get_env(s), e)),
                 Dom>);
int main() { return 42; }
