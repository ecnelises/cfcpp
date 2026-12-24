/* cf-test
purpose = "Retain noncompletion forwarding attributes when transferring."
clauses = ["exec.snd.general", "exec.get.compl.sched", "exec.get.compl.domain", "exec.continues.on"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct Info : std::forwarding_query_t {};
struct S {
  using sender_concept = sender_tag;
  constexpr auto get_env() const noexcept { return prop{Info{}, 42}; }
};
constexpr auto s = continues_on(S{}, inline_scheduler{});
static_assert(get_env(s).query(Info{}) == 42);
int main() { return 42; }
