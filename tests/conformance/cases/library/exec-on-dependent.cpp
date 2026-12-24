/* cf-test
purpose = "Require an origin scheduler for a round trip"
clauses = ["exec.on", "exec.snd.concepts"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(on(inline_scheduler{}, just(42)));
static_assert(dependent_sender<S>);
static_assert(!sender_in<S, env<>>);
int main() { return 42; }
