/* cf-test
purpose = "Filter a custom nonforwarding attribute."
clauses = ["exec.snd.general", "exec.get.compl.sched", "exec.get.compl.domain", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct Info {};
struct S {
  using sender_concept = sender_tag;
  constexpr auto get_env() const noexcept { return prop{Info{}, 42}; }
};
template <class T>
concept Has = requires(const T &s) { get_env(s).query(Info{}); };
static_assert(Has<S>);
static_assert(!Has<decltype(then(S{}, [] {}))>);
int main() { return 42; }
