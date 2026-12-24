/* cf-test
purpose = "Preserve a receiver domain through error recovery."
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
constexpr auto s =
    just_error(42) | upon_error([](int x) noexcept { return x; });
static_assert(
    std::same_as<decltype(get_completion_domain<>(get_env(s), e)), Dom>);
int main() { return 42; }
