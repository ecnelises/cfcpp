/* cf-test
purpose = "Require a start scheduler when connecting the join sender"
clauses = ["exec.counting.scopes.general", "exec.get.start.scheduler"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using J = decltype(std::declval<simple_counting_scope &>().join());
static_assert(sender<J> && dependent_sender<J> && !sender_in<J, env<>>);
int main() { return 42; }
