/* cf-test
purpose = "Forward a custom attribute through a continuation."
clauses = ["exec.snd.general", "exec.get.compl.sched", "exec.get.compl.domain", "exec.then"]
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
constexpr auto s = then(S{}, [] {});
static_assert(get_env(s).query(Info{}) == 42);
int main() { return 42; }
